#include "mmc.h"
#include "errno.h"
#include "sdhci_cdns.h"
#include "Reg_eSys_Fls.h"
#include "Mcal.h"
#include "McalLib.h"
#include "Fls.h"

#define EMMC_BASE                           0xC012000

/* G9 */
#define PIN_MUX_G9_PINCTRL                  (PIN_MUX_G9_BASE + 0x0) /* bit[8:7] */
#define PIN_MUX_G9_PINCTRL_SET              (PIN_MUX_G9_BASE + 0x4)
#define PIN_MUX_G9_PINCTRL_CLR	            (PIN_MUX_G9_BASE + 0x8)
#define PIN_MUX_G9_PAD_RO0                  (PIN_MUX_G9_BASE + 0x9C)
#define PIN_MUX_G9_VDET_RO0                 (PIN_MUX_G9_BASE + 0xAC) /* bit0 */
#define PIN_MUX_G9_EMMC_CMD_SET             (PIN_MUX_G9_BASE + 0x64)
#define PIN_MUX_G9_EMMC_CMD_CLR             (PIN_MUX_G9_BASE + 0x68)
#define PIN_MUX_G9_EMMC_DAT0_SET            (PIN_MUX_G9_BASE + 0x94)
#define PIN_MUX_G9_EMMC_DAT0_CLR            (PIN_MUX_G9_BASE + 0x98)
#define PIN_MUX_G9_EMMC_DAT1_SET            (PIN_MUX_G9_BASE + 0x7C)
#define PIN_MUX_G9_EMMC_DAT1_CLR            (PIN_MUX_G9_BASE + 0x80)
#define PIN_MUX_G9_EMMC_DAT2_SET            (PIN_MUX_G9_BASE + 0x58)
#define PIN_MUX_G9_EMMC_DAT2_CLR            (PIN_MUX_G9_BASE + 0x5C)
#define PIN_MUX_G9_EMMC_DAT3_SET            (PIN_MUX_G9_BASE + 0x88)
#define PIN_MUX_G9_EMMC_DAT3_CLR            (PIN_MUX_G9_BASE + 0x8C)
#define PIN_MUX_G9_EMMC_CLK_SET             (PIN_MUX_G9_BASE + 0x70)
#define PIN_MUX_G9_EMMC_CLK_CLR             (PIN_MUX_G9_BASE + 0x74)
#define PIN_MUX_G9_EMMC_DAT4_SET            (PIN_MUX_G9_BASE + 0x4C)
#define PIN_MUX_G9_EMMC_DAT4_CLR            (PIN_MUX_G9_BASE + 0x50)
#define PIN_MUX_G9_EMMC_DAT5_SET            (PIN_MUX_G9_BASE + 0x34)
#define PIN_MUX_G9_EMMC_DAT5_CLR            (PIN_MUX_G9_BASE + 0x38)
#define PIN_MUX_G9_EMMC_DAT6_SET            (PIN_MUX_G9_BASE + 0x28)
#define PIN_MUX_G9_EMMC_DAT6_CLR            (PIN_MUX_G9_BASE + 0x2C)
#define PIN_MUX_G9_EMMC_DAT7_SET            (PIN_MUX_G9_BASE + 0x10)
#define PIN_MUX_G9_EMMC_DAT7_CLR            (PIN_MUX_G9_BASE + 0x14)
#define PIN_MUX_G9_EMMC_DS_SET              (PIN_MUX_G9_BASE + 0x1C)
#define PIN_MUX_G9_EMMC_DS_CLR              (PIN_MUX_G9_BASE + 0x20)
#define PIN_MUX_G9_EMMC_RESET_N_SET         (PIN_MUX_G9_BASE + 0x40)
#define PIN_MUX_G9_EMMC_RESET_N_CLR         (PIN_MUX_G9_BASE + 0x44)


typedef enum {
	ERASE_OK = 0,
	ERASE_TIMEOUT,
	ERASE_FAIL,
	ERASE_PROCESSING,
} Erase_STAT;

#if defined(FLS_EMMCFLASH_DRIVER)
uint8 part_switch_time;
static uint8 high_capacity = 0;
//mmc card set rca, but sd get rca
static uint16 rca = 1;
uint32 emmc_phy_legacy_delayline = 0;//legacy mode
uint32 emmc_phy_hs_delayline = 0;    // hs mode
uint8 hc_erase_timeout = 0;
uint32 hc_erase_grp_size = 0;
/* adma2 need alignment to 8 */
static uint8 mmc_ext_csd[512] __attribute__((aligned(8)));
uint32 erase_time_total;

//used to compare
uint8 ext_csd_part_support;  //ext_csd[EXT_CSD_PARTITIONING_SUPPORT]
uint8 ext_csd_hc_wp_grp_size; //ext_csd[EXT_CSD_HC_WP_GRP_SIZE]
uint8 ext_csd_rev;  //ext_csd[EXT_CSD_REV]
uint8 ext_csd_sec_cnt[4]; //ext_csd[EXT_CSD_SEC_CNT] 4 bytes

static uint32 freqs[] = {400000, 300000, 200000, 100000};
static int mmc_send_status(void *host, uint32 *status);
static int mmc_select_mode(EMMC_TimingMode mode);
static int mmc_set_clock(void *host, uint32 clock);

static inline void mem_set(void *start, uint8 value, int len)
{
	uint8 *begin = (uint8 *)start;
	while (len--) {
		*begin++ = value;
	}
}

int mmc_set_blocklen(void *host, int len)
{
	struct mmc_cmd cmd;
	int ret = 0;
	int mmc_cmd_len = sizeof(struct mmc_cmd);

	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdidx = MMC_CMD_SET_BLOCKLEN;
	cmd.resp_type = MMC_RSP_R1;
	cmd.cmdarg = len;

	if (sdhci_send_cmd(host, &cmd, NULL_PTR))
		ret = -EMMC_SET_BLKLEN;

	return ret;
}

static int mmc_read_blocks(void *host, void *dst, uint32 start, uint32 blkcnt)
{
	struct mmc_cmd cmd;
	struct mmc_data data;
	int mmc_cmd_len = sizeof(struct mmc_cmd);

	mem_set(&cmd, 0, mmc_cmd_len);
	if (blkcnt > 1)
		cmd.cmdidx = MMC_CMD_READ_MULTIPLE_BLOCK;
	else
		cmd.cmdidx = MMC_CMD_READ_SINGLE_BLOCK;

	//check high capacity
	if (high_capacity)
		cmd.cmdarg = start;
	else
		cmd.cmdarg = start * MMC_MAX_BLOCK_LEN;

	cmd.resp_type = MMC_RSP_R1;

	data.dest = dst;
	data.blocks = blkcnt;
	data.blocksize = MMC_MAX_BLOCK_LEN;
	data.flags = MMC_DATA_READ;

	if (sdhci_send_cmd(host, &cmd, &data))
		return -EMMC_READ_BLK;

	if (blkcnt > 1) {
		mem_set(&cmd, 0, mmc_cmd_len);
		cmd.cmdidx = MMC_CMD_STOP_TRANSMISSION;
		cmd.cmdarg = 0;
		cmd.resp_type = MMC_RSP_R1b;
		if (sdhci_send_cmd(host, &cmd, NULL_PTR)) {
			return -EMMC_RSTOP_TRANS;
		}
	}

	return 0;
}

int emmc_read(uint32 start, uint32 blkcnt, void *dst)
{
	uint32 cur, blocks_todo = blkcnt;
	void *sdhci_host = (void *)(EMMC_BASE + SRS_BASE_OFFSET);

	if (blkcnt == 0)
		return 0;

#if 0  //add check with partition size
	if ((start + blkcnt) > block_dev->lba) {
		printf("MMC: block number 0x" LBAF " exceeds max(0x" LBAF ")\n",
		       start + blkcnt, block_dev->lba);
		return 0;
	}
#endif

	do {
		cur = (blocks_todo > CONFIG_SYS_MMC_MAX_BLK_COUNT) ? CONFIG_SYS_MMC_MAX_BLK_COUNT : blocks_todo;
		if (mmc_read_blocks(sdhci_host, dst, start, cur)) {
			printf("%s: Failed to read blocks\n", __func__);
			return -1;
		}
		blocks_todo -= cur;
		start += cur;
		dst += cur * MMC_MAX_BLOCK_LEN;
	} while (blocks_todo > 0);

	return 0;
}

static int mmc_write_blocks(void *host, uint32 start, uint32 blkcnt, const void *src)
{
	struct mmc_cmd cmd;
	struct mmc_data data;
	int mmc_cmd_len = sizeof(struct mmc_cmd);

	mem_set(&cmd, 0, mmc_cmd_len);
	if (blkcnt == 1)
		cmd.cmdidx = MMC_CMD_WRITE_SINGLE_BLOCK;
	else
		cmd.cmdidx = MMC_CMD_WRITE_MULTIPLE_BLOCK;

	//check high capacity
	if (1)
		cmd.cmdarg = start;
	else
		cmd.cmdarg = start * MMC_MAX_BLOCK_LEN;

	cmd.resp_type = MMC_RSP_R1;

	data.src = src;
	data.blocks = blkcnt;
	data.blocksize = MMC_MAX_BLOCK_LEN;
	data.flags = MMC_DATA_WRITE;

	if (sdhci_send_cmd(host, &cmd, &data)) {
		return -1;
	}

	if (blkcnt > 1) {
		cmd.cmdidx = MMC_CMD_STOP_TRANSMISSION;
		cmd.cmdarg = 0;
		cmd.resp_type = MMC_RSP_R1b;
		if (sdhci_send_cmd(host, &cmd, 0)) {
			return -EMMC_WSTOP_TRANS;
		}
	}
#if 0
	/* Waiting for the ready status */
	if (mmc_poll_for_busy(mmc, timeout_ms))
		return 0;
#endif
	return 0;
}

int emmc_write(uint32 start, uint32 blkcnt, const void *dst)
{
	uint32 cur, blocks_todo = blkcnt;
	void *sdhci_host = (void *)(EMMC_BASE + SRS_BASE_OFFSET);

	if (blkcnt == 0)
		return 0;

#if 0  //add check with partition size
	if ((start + blkcnt) > block_dev->lba) {
		printf("MMC: block number 0x" LBAF " exceeds max(0x" LBAF ")\n",
		       start + blkcnt, block_dev->lba);
		return 0;
	}
#endif

	do {
		cur = (blocks_todo > CONFIG_SYS_MMC_MAX_BLK_COUNT) ? CONFIG_SYS_MMC_MAX_BLK_COUNT : blocks_todo;
		if (mmc_write_blocks(sdhci_host, start, cur, dst)) {
			printf("%s: Failed to write blocks\n", __func__);
			return -1;
		}
		blocks_todo -= cur;
		start += cur;
		dst += cur * MMC_MAX_BLOCK_LEN;
	} while (blocks_todo > 0);

	return 0;
}

static int emmc_wait_erase_timeout(void *host, boolean async)
{
	uint32 status;
	int err;

	while (erase_time_total--) {
		err = mmc_send_status(host, &status);
		if (err) {
			err = ERASE_FAIL;
			printf("send status return failed when erase %u\r\n", erase_time_total);
			goto ret_out;
		}

		if ((status & MMC_STATUS_RDY_FOR_DATA) &&
			((status & MMC_STATUS_CURR_STATE) != MMC_STATE_PRG)) {
			err = ERASE_OK;
			goto ret_out;
		}

		if (async == (boolean)FALSE)
			Mcal_DelayMs(1);
		else {
			err = ERASE_PROCESSING;
			goto ret_out;
		}
	}

	printf("mmc erase timeout\r\n");
	err = ERASE_TIMEOUT;

ret_out:
	return err;
}

static int emmc_send_erase_command(void *host, uint32 start, uint32 blkcnt)
{
	struct mmc_cmd cmd;
	int err, start_cmd, end_cmd;
	int mmc_cmd_len = sizeof(struct mmc_cmd);
	uint32 end = start + blkcnt - 1;

	mem_set(&cmd, 0, mmc_cmd_len);

	start_cmd = MMC_CMD_ERASE_GROUP_START;
	end_cmd = MMC_CMD_ERASE_GROUP_END;

	cmd.cmdidx = start_cmd;
	cmd.cmdarg = start;
	cmd.resp_type = MMC_RSP_R1;
	err = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (err)
		return err;

	cmd.cmdidx = end_cmd;
	cmd.cmdarg = end;
	cmd.resp_type = MMC_RSP_R1;
	err = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (err)
		return err;

	cmd.cmdidx = MMC_CMD_ERASE;
	cmd.cmdarg = MMC_ERASE_ARG;
	cmd.resp_type = MMC_RSP_R1b;
	err = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (err)
		return err;

	return 0;
}

int emmc_erase_async(uint32 start, uint32 blkcnt)
{
	/* the start and blkcnt has checked in called entry */
	void *sdhci_host = (void *)(EMMC_BASE + SRS_BASE_OFFSET);
	int err;
	uint32 erase_grp;
	uint32 end = start + blkcnt - 1;

	if (erase_time_total == 0) {
		erase_grp = end / hc_erase_grp_size - start /hc_erase_grp_size + 1;
		erase_time_total = erase_grp * hc_erase_timeout;

		err = emmc_send_erase_command(sdhci_host, start, blkcnt);
		if (err)
			goto ret_out;
	}
	err = emmc_wait_erase_timeout(sdhci_host, (boolean)TRUE);
	if (err == ERASE_FAIL || err == ERASE_TIMEOUT) {
		err = -1;
		erase_time_total = 0;
	} else if (err == ERASE_OK) {
		erase_time_total = 0;
	}

ret_out:
	return err;
}

int emmc_erase(uint32 start, uint32 blkcnt)
{
	/* the start and blkcnt has checked in called entry */
	void *sdhci_host = (void *)(EMMC_BASE + SRS_BASE_OFFSET);
	int err;
	uint32 erase_grp;
	uint32 end = start + blkcnt - 1;

	erase_grp = end / hc_erase_grp_size - start /hc_erase_grp_size + 1;
	erase_time_total = erase_grp * hc_erase_timeout;

	err = emmc_send_erase_command(sdhci_host, start, blkcnt);
	if (err)
		goto err_out;

	err = emmc_wait_erase_timeout(sdhci_host, (boolean)FALSE);
	if (err == ERASE_OK)
		return 0;
	else
		err = -1;

err_out:
	printf("mmc erase failed\n");
	return err;
}

static int mmc_send_status(void *host, uint32 *status)
{
	struct mmc_cmd cmd;
	int err, retries = 5;
	int mmc_cmd_len = sizeof(struct mmc_cmd);

	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdidx = MMC_CMD_SEND_STATUS;
	cmd.resp_type = MMC_RSP_R1;
	cmd.cmdarg = rca << 16;

	while (retries--) {
		err = sdhci_send_cmd(host, &cmd, NULL_PTR);
		if (!err) {
			*status = cmd.response[0];
			return 0;
		}
	}
	return -EMMC_GET_STATUS;
}

int mmc_switch(void *host, uint8 set, uint8 index, uint8 value)
{
	uint32 status;
	struct mmc_cmd cmd;
	int timeout_ms = DEFAULT_CMD6_TIMEOUT_MS;
	int is_part_switch = (set == EXT_CSD_CMD_SET_NORMAL) &&
				  (index == EXT_CSD_PART_CONF);
	int retries = 3;
	int ret;
	int mmc_cmd_len = sizeof(struct mmc_cmd);

	if (is_part_switch	&& part_switch_time)
		timeout_ms = part_switch_time * 10;

	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdidx = MMC_CMD_SWITCH;
	cmd.resp_type = MMC_RSP_R1b;
	cmd.cmdarg = (MMC_SWITCH_MODE_WRITE_BYTE << 24) |
				 (index << 16) |
				 (value << 8);

	do {
		ret = sdhci_send_cmd(host, &cmd, NULL_PTR);
	} while (ret && retries-- > 0);

	if (ret)
		return -EEMMC_CMD_SWITCH;

	//calculate retries accroding to timeout_ms
	retries = timeout_ms * 1000 / 100;
	do {
		ret = mmc_send_status(host, &status);

		if (!ret && (status & MMC_STATUS_SWITCH_ERROR)) {
			return -EEMMC_CMD_SWITCH;
		}
		if (!ret && (status & MMC_STATUS_RDY_FOR_DATA))
			return 0;

		Mcal_DelayUs(100);
	} while (retries--);

	return -EEMMC_CMD_SWITCH;
}

static int mmc_send_ext_csd(void *host, uint8 *ext_csd)
{
	struct mmc_cmd cmd;
	struct mmc_data data;
	int ret;
	int mmc_cmd_len = sizeof(struct mmc_cmd);
	mem_set(&cmd, 0, mmc_cmd_len);
	/* Get the Card Status Register */
	cmd.cmdidx = MMC_CMD_SEND_EXT_CSD;
	cmd.resp_type = MMC_RSP_R1;
	cmd.cmdarg = 0;

	data.dest = (char *)ext_csd;
	data.blocks = 1;
	data.blocksize = MMC_MAX_BLOCK_LEN;
	data.flags = MMC_DATA_READ;

	ret = sdhci_send_cmd(host, &cmd, &data);
	if (ret) {
		return -EEMMC_EXT_CSD;
	}

	return ret;
}

#if 0
static int emmc_select_bus_width(void *host, int w)
{
	int err;
	uint8 ext_bus_width = 0;

	/* emmc default 1 bit */
	if ((w != 1) && (w != 4) && (w != 8))
		return -1;
	if (1 == w) {
		ext_bus_width = 0;
	} else if (4 == w) {
		ext_bus_width = 1;
	} else if (8 == w) {
		ext_bus_width = 2;
	} else {
		//printf("emmc set bus width param error");
		return -1;
	}

	/* configure the bus width (card + host) */
	err = mmc_switch(host, EXT_CSD_CMD_SET_NORMAL, EXT_CSD_BUS_WIDTH,
						ext_bus_width);
	return err;
}
#endif

static int mmc_startup(void *host, CARD_TYPE card_type)
{
	int ret = 0;
	uint8 mmc_version = 0;
	struct mmc_cmd cmd;
	int mmc_cmd_len = sizeof(struct mmc_cmd);

	/* Put the Card in Identify Mode */
	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdidx = MMC_CMD_ALL_SEND_CID;
	cmd.resp_type = MMC_RSP_R2;
	cmd.cmdarg = 0;
	ret = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (ret) {
		return -EEMMC_CID;
	}

	/* set rsa emmc set rca, but sd get rca */
	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdidx = MMC_CMD_SET_RELATIVE_ADDR;
	if (card_type == CARD_EMMC) {
		cmd.cmdarg = rca << 16;
	} else {
		cmd.cmdarg = 0;
	}
	cmd.resp_type = MMC_RSP_R1;
	ret = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (ret) {
		return -EMMC_SET_RCA;
	}
	if (card_type == CARD_SD)
		rca = (cmd.response[0] >> 16) & 0xFFFF;

	/* Get the Card-Specific Data */
	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdidx = MMC_CMD_SEND_CSD;
	cmd.resp_type = MMC_RSP_R2;
	cmd.cmdarg = rca << 16;
	ret = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (ret) {
		return -EMMC_CSD;
	}
	mmc_version = (cmd.response[0] >> 26) & 0xF;
	/* mmc version low than 4 don't support EXT_CSD*/
	if (card_type == CARD_EMMC && mmc_version < 4)
		return -EEVERSION_L4;

	/* Select the card, and put it into Transfer Mode */
	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdidx = MMC_CMD_SELECT_CARD;
	cmd.resp_type = MMC_RSP_R1;
	cmd.cmdarg = rca << 16;
	ret = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (ret) {
		return -EMMC_SELECT_CARD;
	}

	return 0;
}

int get_emmc_voltage(void)
{
	uint32 val;

	val = readl(PIN_MUX_G9_VDET_RO0);
	/* 0: 3.3V   1: 1.8V */
	if (val & BIT(0)) { //3.3v
		return 0;
	} else { //1.8v
		return 1;
	}
}

int emmc_init_card(void *host, CARD_TYPE card_type)
{
	int ret;
	struct mmc_cmd cmd;
	int mmc_cmd_len = sizeof(struct mmc_cmd);
	int timeout = 2000000; //2S
	int time = 0;
	uint32 ocr = 0;

	/* set default */
	high_capacity = 0;
	rca = 1;

	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdarg = 0x0;
	cmd.cmdidx = MMC_CMD_GO_IDLE_STATE;
	cmd.resp_type = MMC_RSP_NONE;
	ret = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (ret)
		return ret;
	Mcal_DelayUs(1000);//in kernel delay 2ms

	mem_set(&cmd, 0, mmc_cmd_len);
	cmd.cmdarg = 0x0;
	cmd.cmdidx = MMC_CMD_SEND_OP_COND;
	cmd.resp_type = MMC_RSP_R3;
	ret = sdhci_send_cmd(host, &cmd, NULL_PTR);
	if (!ret) {
		ocr = cmd.response[0];
	} else {
		return -EMMC_OCR;
	}

	/* emmc not support 1.8V IO */
	if (ocr != 0 && !(ocr & EMMC_IO_1V8)) {
		printf("warning: ocr not suppoer 1.8V\n");
	}

	/* The Device shall complete its initialization within 1 second from the first CMD1 with a valid
	 * OCR range if boot operation is not executed.
	 */
	time = Mcal_GetCurrTime(TIME_USEC);
	while (Mcal_GetCurrTime(TIME_USEC) - time < timeout) {
		mem_set(&cmd, 0, mmc_cmd_len);
		if (get_emmc_voltage()) {
			cmd.cmdarg = EMMC_HCS | EMMC_IO_1V8 ;
		} else {
			cmd.cmdarg = EMMC_HCS | EMMC_IO_3V3 ;
		}
		cmd.cmdidx = MMC_CMD_SEND_OP_COND;
		cmd.resp_type = MMC_RSP_R3;
		ret = sdhci_send_cmd(host, &cmd, NULL_PTR);
		if (ret)
			return ret;
		if (cmd.response[0] & OCR_BUSY)
			break;
		Mcal_DelayUs(10);
	}
	if (!(cmd.response[0] & OCR_BUSY)) {
		return -EMMC_OCR;
	}

	if (cmd.response[0] & OCR_HCS)
		high_capacity = 1;

	//mmc send cmd1... to transfer mode
	ret = mmc_startup(host, CARD_EMMC);

	return ret;
}

#define EMMC_RSTN_GPIO_OFFSET    0x48    //GPIO6_A17
#if 0
#define EMMC_PWR_EN_GPIO_OFFSET  0x14    //GPIO5_A04

void emmc_set_power(void)
{
	/* emmc_power_en pin defconfig func 6:GPIO5_A04, set output high*/
	writel(0x3, (GPIO5_BASE + EMMC_PWR_EN_GPIO_OFFSET));
}
#endif

static void emmc_pins_config(void)
{
	/* eMMC card power supply */
	//emmc_set_power();
	/* emmc cmd/data pad set to pu , ds pin defconfig set to pd,  enable schmit, clk pin defconfig disable pu/pd */
	writel(BIT(7), PIN_MUX_G9_EMMC_DAT7_SET);
	writel(BIT(7), PIN_MUX_G9_EMMC_DAT6_SET);
	writel(BIT(7), PIN_MUX_G9_EMMC_DAT5_SET);
	writel(BIT(7), PIN_MUX_G9_EMMC_DAT4_SET);
	writel(BIT(7), PIN_MUX_G9_EMMC_DAT3_SET);
	writel(BIT(7), PIN_MUX_G9_EMMC_DAT2_SET);
	writel(BIT(7), PIN_MUX_G9_EMMC_DAT1_SET);
	writel(BIT(7), PIN_MUX_G9_EMMC_DAT0_SET);
	writel(BIT(7), PIN_MUX_G9_EMMC_CMD_SET);
	writel(BIT(6), PIN_MUX_G9_EMMC_DS_SET);

	/* emmc_reset_n pin need switch to GPIO6_A17, pu, then can output 0 or 1 */
	writel(0x60083, PIN_MUX_G9_EMMC_RESET_N_SET);

	//default output high
	writel(0x3, (GPIO6_BASE + EMMC_RSTN_GPIO_OFFSET));
}

void emmc_reset(void)
{
	//JEDEC Standard No. 84-B51, RST_n to Command time min 200us, tRSTW RST_n pulse width min 1us.
	writel(0x2, (GPIO6_BASE + EMMC_RSTN_GPIO_OFFSET));
	Mcal_DelayUs(10);
	writel(0x3, (GPIO6_BASE + EMMC_RSTN_GPIO_OFFSET));
	Mcal_DelayUs(200);//200us delete
}

static uint32 mmc_mode2freq(EMMC_TimingMode mode)
{
	static const int freqs[] = {
	      [MMC_TIMING_LEGACY]		= 25000000,
	      [MMC_TIMING_MMC_HS]		= 26000000,
	      [MMC_TIMING_MMC_DDR52]	= 52000000,
	      [MMC_TIMING_MMC_HS200]	= 200000000,
	      [MMC_TIMING_MMC_HS400]	= 200000000,
	      [MMC_TIMING_MMC_HS400ES]	= 200000000,
	};

	if (mode >= MMC_TIMING_MMC_HS400ES)
		return 0;
	else
		return freqs[mode];
}

static uint8 mmc_mode2extcsd(EMMC_TimingMode mode, int buswidth)
{
	switch (mode) {
	case MMC_TIMING_LEGACY:
	case MMC_TIMING_MMC_HS:
		return ((buswidth == 8) ? EXT_CSD_BUS_WIDTH_8 : ((buswidth == 4) ? EXT_CSD_BUS_WIDTH_4 : EXT_CSD_BUS_WIDTH_1));
	case MMC_TIMING_MMC_DDR52:
		return ((buswidth == 8) ? EXT_CSD_DDR_BUS_WIDTH_8 : EXT_CSD_DDR_BUS_WIDTH_4);
	case MMC_TIMING_MMC_HS200:
		return ((buswidth == 8) ? EXT_CSD_BUS_WIDTH_8 : EXT_CSD_BUS_WIDTH_4);
	case MMC_TIMING_MMC_HS400:
	case MMC_TIMING_MMC_HS400ES:
		return EXT_CSD_DDR_BUS_WIDTH_8;
	}

	printf("unsupported mode %d for ext_csd bus width\n", mode);
	return -1;
}

static int mmc_set_ios(void *host)
{
	uint32 clk = mmc_mode2freq(Fls_DrvObj.timingMode);

	sdhci_set_emmc_bus_mode(host, Fls_DrvObj.timingMode);

	sdhci_set_clock(host, clk, CLK_200M);

	sdhci_set_bus_width(host, Fls_DrvObj.xferlines);

	return 0;
}

static int mmc_set_card_speed(void *host, EMMC_TimingMode mode, boolean hsdowngrade)
{
	int err;
	int speed_bits;

	//ALLOC_CACHE_ALIGN_BUFFER(u8, test_csd, MMC_MAX_BLOCK_LEN);

	switch (mode) {
	case MMC_TIMING_MMC_HS:
	case MMC_TIMING_MMC_DDR52:
		speed_bits = EXT_CSD_TIMING_HS;
		break;
	case MMC_TIMING_MMC_HS200:
		speed_bits = EXT_CSD_TIMING_HS200;
		break;
	case MMC_TIMING_MMC_HS400:
		speed_bits = EXT_CSD_TIMING_HS400;
		break;
	case MMC_TIMING_MMC_HS400ES:
		speed_bits = EXT_CSD_TIMING_HS400;
		break;
	case MMC_TIMING_LEGACY:
		speed_bits = EXT_CSD_TIMING_LEGACY;
		break;
	default:
		return -EINVAL;
	}

	err = mmc_switch(host, EXT_CSD_CMD_SET_NORMAL, EXT_CSD_HS_TIMING, speed_bits);
	if (err)
		return err;

	/*
	 * In case the eMMC is in HS200/HS400 mode and we are downgrading
	 * to HS mode, the card clock are still running much faster than
	 * the supported HS mode clock, so we can not reliably read out
	 * Extended CSD. Reconfigure the controller to run at HS mode.
	 */
	if (hsdowngrade) {
		mmc_select_mode(MMC_TIMING_MMC_HS);
		mmc_set_clock(host, mmc_mode2freq(MMC_TIMING_MMC_HS));
	}
#if 0  //check result
	if ((mode == MMC_HS) || (mode == MMC_HS_52)) {
		/* Now check to see that it worked */
		err = mmc_send_ext_csd(mmc, test_csd);
		if (err)
			return err;

		/* No high-speed support */
		if (!test_csd[EXT_CSD_HS_TIMING])
			return -ENOTSUPP;
	}
#endif
	return 0;
}

static int mmc_set_bus_width(void *host, int width)
{
	Fls_DrvObj.xferlines = width;

	return mmc_set_ios(host);
}

static int mmc_select_mode(EMMC_TimingMode mode)
{
	Fls_DrvObj.timingMode = mode;
	Fls_DrvObj.clkSpeed = mmc_mode2freq(mode);

	return 0;
}

static int mmc_set_clock(void *host, uint32 clock)
{
	Fls_DrvObj.clkSpeed = clock;

	return mmc_set_ios(host);
}

static int mmc_set_enhanced_strobe(void *host)
{
	sdhci_set_emmc_bus_mode(host, MMC_TIMING_MMC_HS400ES);
	return 0;
}

static int mmc_select_hs400es(void *host)
{
	int err;

#if 0  //I think it not needed since do it beforce enter here
	err = mmc_set_card_speed(host, MMC_TIMING_MMC_HS, true);
	if (err)
		return err;
#endif
	/* set emmc side 8bitDDR and strobe */
	err = mmc_switch(host, EXT_CSD_CMD_SET_NORMAL, EXT_CSD_BUS_WIDTH,
			 EXT_CSD_BUS_WIDTH_8 | EXT_CSD_DDR_FLAG |
			 EXT_CSD_BUS_WIDTH_STROBE);
	if (err) {
		printf("switch to bus width for hs400 failed\n");
		return err;
	}

	/* set emmc side set HS400 mode */
	err = mmc_set_card_speed(host, MMC_TIMING_MMC_HS400ES, FALSE);
	if (err)
		return err;

	/* set host hs400 mode and upgrade freq */
	mmc_select_mode(MMC_TIMING_MMC_HS400);
	err = mmc_set_clock(host, mmc_mode2freq(MMC_TIMING_MMC_HS400));
	if (err)
		return err;

	/* set host hs400es */
	return mmc_set_enhanced_strobe(host);
}

static int mmc_select_hs400(void *host)
{
	//not support hs400, may later if need
	return -1;
}
#ifdef MMC_SUPPORTS_TUNING
static int mmc_execute_tuning(void *host, uint32 opcode)
{
	//not support, may later if need
	return -1;
}
#endif
static int mmc_read_and_compare_ext_csd(void *host)
{
	int err;

	mem_set(mmc_ext_csd, 0, 512);
	err = mmc_send_ext_csd(host, mmc_ext_csd);
	if (err)
		return err;

	/* Only compare read only fields */
	if (ext_csd_part_support
		== mmc_ext_csd[EXT_CSD_PARTITIONING_SUPPORT] &&
	    ext_csd_hc_wp_grp_size
		== mmc_ext_csd[EXT_CSD_HC_WP_GRP_SIZE] &&
	    ext_csd_rev
		== mmc_ext_csd[EXT_CSD_REV] &&
	    hc_erase_grp_size
		== mmc_ext_csd[EXT_CSD_HC_ERASE_GRP_SIZE] * 1024 &&
	    ax_memcmp(ext_csd_sec_cnt,
		   &mmc_ext_csd[EXT_CSD_SEC_CNT], 4) == 0)
		return 0;

	return -1;
}

static int mmc_select_mode_and_width(void *host)
{
	int err = 0;
	uint8 ext_csd_bits;
#if 0   //finnaly use it
	EMMC_TimingMode selected_mode = Fls_DrvObj.CfgPtr->timingMode;
	int selected_bus_width = Fls_DrvObj.CfgPtr->xferlines == FLS_XFER_LINES_OCTAL ? 8 :
				(Fls_DrvObj.CfgPtr->xferlines == FLS_XFER_LINES_QUAD ? 4 : 1);
#else  //TEST
	EMMC_TimingMode selected_mode = MMC_TIMING_MMC_HS400ES;
	int selected_bus_width = 8;
#endif
	/*
	 * In case the eMMC is in HS200/HS400 mode, downgrade to HS mode
	 * before doing anything else, since a transition from either of
	 * the HS200/HS400 mode directly to legacy mode is not supported.
	 */
	if (selected_mode == MMC_TIMING_MMC_HS200 ||
	    selected_mode == MMC_TIMING_MMC_HS400 ||
	    selected_mode == MMC_TIMING_MMC_HS400ES)
		mmc_set_card_speed(host, MMC_TIMING_MMC_HS, TRUE);
	else
		mmc_set_clock(host, mmc_mode2freq(MMC_TIMING_LEGACY));

	/* configure the bus width (card + host) */
	ext_csd_bits = mmc_mode2extcsd(selected_mode, selected_bus_width);
	err = mmc_switch(host, EXT_CSD_CMD_SET_NORMAL,
		    EXT_CSD_BUS_WIDTH,
		    ext_csd_bits & ~EXT_CSD_DDR_FLAG);
	if (err)
		goto error_ret;

	mmc_set_bus_width(host, selected_bus_width);

	if (selected_mode == MMC_TIMING_MMC_HS400) {
		err = mmc_select_hs400(host);
		if (err) {
			printf("Select HS400 failed %d\n", err);
			goto error_ret;
		}
	} else if (selected_mode == MMC_TIMING_MMC_HS400ES) {
		err = mmc_select_hs400es(host);
		if (err) {
			printf("Select HS400ES failed %d\n",
			       err);
			goto error_ret;
		}
	} else {
		/* configure the bus speed (card) */
		err = mmc_set_card_speed(host, selected_mode, FALSE);
		if (err)
			goto error_ret;

		/*
		 * configure the bus width AND the ddr mode
		 * (card). The host side will be taken care
		 * of in the next step
		 */
		if (ext_csd_bits & EXT_CSD_DDR_FLAG) {
			err = mmc_switch(host,
					 EXT_CSD_CMD_SET_NORMAL,
					 EXT_CSD_BUS_WIDTH,
					 ext_csd_bits);
			if (err)
				goto error_ret;
		}

		/* configure the bus mode (host) */
		mmc_select_mode(selected_mode);
		mmc_set_clock(host, mmc_mode2freq(selected_mode));
#ifdef MMC_SUPPORTS_TUNING
		/* execute tuning if needed */
		if ((selected_mode == MMC_TIMING_MMC_HS200) || (selected_mode == MMC_TIMING_MMC_HS400)) {
			err = mmc_execute_tuning(host, mwt->tuning);
			if (err) {
				printf("tuning failed : %d\n", err);
				goto error_ret;
			}
		}
#endif
	}

	/* do a transfer to check the configuration */
	err = mmc_read_and_compare_ext_csd(host);
	if (!err)
		return 0;
	else
		printf("ext_csd compare failed : %d\n", err);
error_ret:
	/* if an error occurred, revert to a safer bus mode */
	mmc_switch(host, EXT_CSD_CMD_SET_NORMAL,
		   EXT_CSD_BUS_WIDTH, EXT_CSD_BUS_WIDTH_1);
	mmc_select_mode(MMC_TIMING_LEGACY);
	mmc_set_bus_width(host, 1);


	printf("unable to select mode : %d\n", err);

	return -2;
}

static int emmc_ext_csd_parse_and_config(void *host, uint8 *mmc_ext_csd)
{
	int err;

	err = mmc_switch(host, EXT_CSD_CMD_SET_NORMAL,
				 EXT_CSD_ERASE_GROUP_DEF, 1);
	if (err)
		return err;

	hc_erase_timeout = 300 * mmc_ext_csd[EXT_CSD_ERASE_TIMEOUT_MULT];
	hc_erase_grp_size = 1024 * mmc_ext_csd[EXT_CSD_HC_ERASE_GRP_SIZE];
	mmc_ext_csd[EXT_CSD_ERASE_GROUP_DEF] = 1;

	ext_csd_part_support = mmc_ext_csd[EXT_CSD_PARTITIONING_SUPPORT];
	ext_csd_hc_wp_grp_size = mmc_ext_csd[EXT_CSD_HC_WP_GRP_SIZE];
	ext_csd_rev = mmc_ext_csd[EXT_CSD_REV];
	memcpy(ext_csd_sec_cnt, &mmc_ext_csd[EXT_CSD_SEC_CNT], 4);

	return 0;
}

int emmc_init(void)
{
	int ret, i;
	int clk_cnt = sizeof(freqs) / sizeof(freqs[0]);
	void *sdhci_host = (void *)(EMMC_BASE + SRS_BASE_OFFSET);

	/* set clk source to 200M is default, needn't configure*/
	/* pins config */
	emmc_pins_config();
	for (i = 0; i < clk_cnt; i++) {
		ret  = sdhci_host_init(sdhci_host, CARD_EMMC);
		if (ret) {
			printf("host init fail\n\r");
			continue;
		}

		ret = sdhci_host_start(sdhci_host, CARD_EMMC);
		if (ret) {
			printf("emmc host start fail\n\r");
			continue;
		}

		emmc_reset(); //rst

		/* enable low than 400Khz to initialize emmc card */
		ret = sdhci_set_clock(sdhci_host, freqs[i], CLK_200M);
		if (ret) {
			printf("set clock to %d fail\n\r", freqs[i]);
			continue;
		}
		Mcal_DelayUs(1000);
		ret = emmc_init_card(sdhci_host, CARD_EMMC);
		if (ret) {
			printf("emmc init card fail\n\r");
			continue;
		}

		/* set block len */
		ret = mmc_set_blocklen(sdhci_host, MMC_MAX_BLOCK_LEN);
		if (ret) {
			printf("set blocklen fail\n\r");
			continue;
		}

		break;
	}

	ret = mmc_send_ext_csd(sdhci_host, mmc_ext_csd);
	if (ret) {
		printf("send ext_csd fail\n\r");
		return ret;
	}

	ret = emmc_ext_csd_parse_and_config(sdhci_host, mmc_ext_csd);
	if (ret) {
		printf("parse ext_csd fail\n\r");
		return ret;
	}

	ret = mmc_select_mode_and_width(sdhci_host);
	if (ret)
		printf("select mode and width fail\n\r");

	return ret;
}
#endif
