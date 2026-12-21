#include "core.h"
#include "Platform_Types.h"


void local_irq_enable(void)
{
	asm volatile(
		"	cpsie i			/* arch_local_irq_enable*/"
		:
		:
		: "memory", "cc");
}

void local_irq_disable(void)
{
	asm volatile(
		"	cpsid i			/* arch_local_irq_disable*/"
		:
		:
		: "memory", "cc");
}

uint32 local_irq_save(void)
{
	uint32 flags;

	asm volatile(
		"	mrs	%0, cpsr	/* arch_local_irq_save*/\n"
		"	cpsid	i"
		: "=r" (flags) : : "memory", "cc");
	return flags;
}

void local_irq_restore(uint32 flags)
{
	asm volatile(
		"	msr	cpsr_c, %0	/* local_irq_restore*/"
		:
		: "r" (flags)
		: "memory", "cc");
}

void cache_clean(const void * addr, uint32 size)
{
	uint32 i, firstAddr, lastAddr;
	uint32 cacheLineSize = armR5CacheGetDcacheLineSize();

	/* Calculate the last address */
	lastAddr = (uint32) addr + size;

	/* find the first address for cache clean */
	firstAddr = (uint32 ) addr & ~(cacheLineSize -1U);

	for (i = firstAddr; i < lastAddr; i+=cacheLineSize)
	{
		/* clean single entry in DCache to PoC */
		armR5CacheCleanDcacheMva(i);
	}

	return;
}

void cache_inval(const void * addr, uint32 size)
{
	uint32 i, firstAddr, lastAddr;
	uint32 cacheLineSize = armR5CacheGetDcacheLineSize();

	/* Calculate the last address */
	lastAddr = (uint32) addr + size;

	/* find the first address for cache invalidate */
	firstAddr = (uint32 ) addr & ~(cacheLineSize -1U);

	for (i = firstAddr; i < lastAddr; i+=cacheLineSize)
	{
		/* invalidate single entry in DCache */
		armR5CacheInvalidateDcacheMva(i);
	}

	return;
}

void cache_clean_inval(const void * addr, uint32 size)
{
	uint32 i, firstAddr, lastAddr;
	uint32 cacheLineSize = armR5CacheGetDcacheLineSize();

	/* Calculate the last address */
	lastAddr = (uint32) addr + size;

	/* find the first address for cache clean and invalidate */
	firstAddr = (uint32 ) addr & ~(cacheLineSize -1U);

	for (i = firstAddr; i < lastAddr; i+=cacheLineSize)
	{
		/* clean and invalidate single entry in DCache to PoC */
		armR5CacheCleanInvalidateDcacheMva(i);
	}

	return;
}




int MpuCfgRegion(ArmR5MpuRegionCfg *mpuRegionCfg)
{
	uint32 regionNum = 0, baseAddrRegVal = 0, sizeRegVal = 0, accessCtrlRegVal = 0;

	if(NULL_PTR == mpuRegionCfg) {
		return -EFAULT;
	}

	if( (uint32)mpuRegionCfg->regionId >= armR5MpuGetNumRegions()) {
		return -EINVAL;
	}

	if(ARM_R5_MPU_REGION_SIZE_4GB == mpuRegionCfg->size) {
		if(0x0U != mpuRegionCfg->baseAddr) {
			return -EINVAL;
		}
	} else if(0U != ((mpuRegionCfg->baseAddr) % ((uint32)1U << (1U + (uint32)mpuRegionCfg->size)))) {
		return -EINVAL;
	}

	regionNum      = (uint32)mpuRegionCfg->regionId;
	baseAddrRegVal = mpuRegionCfg->baseAddr;

	sizeRegVal = ((((uint32)mpuRegionCfg->subRegionEnable) << ARM_R5_MPU_REGION_SZEN_SRD_SHIFT) \
			    | (((uint32)mpuRegionCfg->size) << ARM_R5_MPU_REGION_SZEN_SZ_SHIFT) | ((uint32)mpuRegionCfg->enable));

	accessCtrlRegVal = ((((uint32)mpuRegionCfg->exeNeverControl) << ARM_R5_MPU_REGION_AC_XN_SHIFT) \
					  | (((uint32)mpuRegionCfg->accessPermission) << ARM_R5_MPU_REGION_AC_AP_SHIFT) \
					  | ((((uint32)mpuRegionCfg->memAttr & ARM_R5_MEM_ATTR_TEX_MASK) >> ARM_R5_MEM_ATTR_TEX_SHIFT) << ARM_R5_MPU_REGION_AC_TEX_SHIFT) \
					  | ((uint32)mpuRegionCfg->memAttr & ARM_R5_MEM_ATTR_CB_MASK) \
					  | (((uint32)mpuRegionCfg->shareable) << ARM_R5_MPU_REGION_AC_S_SHIFT));

	armR5MpuCfgRegion(regionNum, baseAddrRegVal, sizeRegVal, accessCtrlRegVal);

	return 0;
}

int MpuGetRegion(ArmR5MpuRegionIndex regionId, ArmR5MpuRegionCfg *mpuRegionCfg)
{
	uint32 baseAddrRegVal = 0, sizeRegVal = 0, accessCtrlRegVal = 0;

	if(NULL_PTR == mpuRegionCfg) {
		return -EFAULT;
	}

	if((uint32)regionId >= armR5MpuGetNumRegions()) {
		return -EINVAL;
	}

	baseAddrRegVal   = armR5MpuGetRegionBaseAddr((uint32)regionId);
	sizeRegVal       = armR5MpuGetRegionSizeEn((uint32)regionId);
	accessCtrlRegVal = armR5MpuGetRegionAttrAccessCtrl((uint32)regionId);

	mpuRegionCfg->regionId = regionId;
	mpuRegionCfg->baseAddr = baseAddrRegVal;

	mpuRegionCfg->subRegionEnable = (ArmR5MpuSubRegionEnable)((sizeRegVal & ARM_R5_MPU_REGION_SZEN_SRD_MASK) >> ARM_R5_MPU_REGION_SZEN_SRD_SHIFT);
	mpuRegionCfg->size            = (ArmR5MpuRegionSize)((sizeRegVal & ARM_R5_MPU_REGION_SZEN_SZ_MASK)  >> ARM_R5_MPU_REGION_SZEN_SZ_SHIFT);
	mpuRegionCfg->enable          = (ArmR5MpuRegionEnableCtrl)((sizeRegVal & ARM_R5_MPU_REGION_SZEN_EN_MASK));

	mpuRegionCfg->exeNeverControl  = (ArmR5MpuRegionExeCtrl)((accessCtrlRegVal & ARM_R5_MPU_REGION_AC_XN_MASK) >> ARM_R5_MPU_REGION_AC_XN_SHIFT);
	mpuRegionCfg->accessPermission = (ArmR5MpuRegionAccessPerm)((accessCtrlRegVal & ARM_R5_MPU_REGION_AC_AP_MASK) >> ARM_R5_MPU_REGION_AC_AP_SHIFT);
	mpuRegionCfg->memAttr          = (ArmR5MpuRegionMemAttr)((((accessCtrlRegVal & ARM_R5_MPU_REGION_AC_TEX_MASK) >> ARM_R5_MPU_REGION_AC_TEX_SHIFT)  << ARM_R5_MEM_ATTR_TEX_SHIFT)
									 | (accessCtrlRegVal & ARM_R5_MPU_REGION_AC_CB_MASK));
	mpuRegionCfg->shareable        = (ArmR5MpuRegionShareCtrl)((accessCtrlRegVal & ARM_R5_MPU_REGION_AC_S_MASK) >> ARM_R5_MPU_REGION_AC_S_SHIFT);

	return 0;
}

int MpuGetAllRegions(ArmR5MpuRegionCfg *mpuAllRegionsCfg)
{
	uint32 regionid = 0;
	int ret  = 0;

	if(NULL_PTR == mpuAllRegionsCfg) {
		return -EFAULT;
	}

	for(regionid = 0; regionid < armR5MpuGetNumRegions(); regionid++)
	{
		ret = MpuGetRegion((ArmR5MpuRegionIndex)regionid, &mpuAllRegionsCfg[regionid]);
		if(0 != ret) {
			return ret;
		}
	}

	return 0;
}

