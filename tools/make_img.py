"""
Sign the build output of mcal_tpl (MCAL + Trampoline) for flashing on the
AXERA M57 Safety Island.

    mcal_tpl.bin  ->  mcal_tpl_signed.img   (written next to the .bin by default)

With no -i it signs the bin that setup/New-McalTplProject.ps1 + SES build:
    ../segger/Output/Debug/Exe/mcal_tpl.bin

Self-contained: the SDK files it needs are in ./sdk next to this script, in the same
layout as the SDK "package/build/build" folder:
    sdk/scripts/imgsign/img_sign.py, generate_spi_mem_op.py
    sdk/scripts/flash_config/NOR.yaml
So it runs on any PC (Windows or Linux) with Python 3 and the packages in
requirements.txt (pip install -r requirements.txt). No SDK install and no toolchain
are needed. --sdk <SDK>/package/build/build uses a full SDK instead of ./sdk.

Same settings as the SDK Demo makefile "install" target (PLAT=demo_nor_nand):
    img_sign.py -i <bin> -o <signed.img> -prv private.pem -pub public.pem
                -cap 0x0 -pre 0x37000 -flash NOR
  * Keys: ./keys/public.pem + private.pem = the Axera SDK sample RSA-2048 keys
    (tools/imgsign/ in the SDK's tools.tar.gz), kept in the repo like the SDK does.
    Replace them (or pass --pub/--prv) if the chip uses its own fused key.
  * Capability 0x0: no gzip.
  * No -ddrbin: this image has no DDR part (.ddr_text/.ddr_rodata/.ddr_data are empty).
    The script stops with an error if the .elf next to the .bin ever gets DDR content.

Usage:
    python make_img.py
    python make_img.py -i <path>/mcal_tpl.bin
    python make_img.py -i <path>/mcal_tpl.bin -o <path>/mcal_tpl_signed.img
    python make_img.py -i <path>/mcal_tpl.bin --pub public.pem --prv private.pem

Flash the resulting mcal_tpl_signed.img with AXDL into RTOS_A (and RTOS_B if wanted),
the partitions where the SDK puts Mcal_Demo_signed.img.
"""
import argparse
import os
import struct
import sys

sys.dont_write_bytecode = True  # no __pycache__ inside sdk/ (keeps the repo clean)

HERE = os.path.dirname(os.path.abspath(__file__))
BUNDLED_SDK = os.path.join(HERE, "sdk")
DEFAULT_KEY_DIR = os.path.join(HERE, "keys")
DEFAULT_BIN = os.path.normpath(os.path.join(HERE, "..", "segger", "Output", "Debug", "Exe", "mcal_tpl.bin"))
ELF_NAME = "mcal_tpl.elf"      # .elf next to the .bin (SEGGER project output name)
IMG_NAME = "mcal_tpl_signed"   # signed output name

PRE_IMG_SIZE = 0x37000   # Demo/makefile PRE_IMG_SIZE
SBL_FLASH = "NOR"        # demo_nor_nand: SBL_FLASH
CAPABILITY = 0x0         # RSA-2048, no gzip
DDR_SECTIONS = (b".ddr_text", b".ddr_rodata", b".ddr_data")


def ddr_sections_size(elf):
    """Total size of .ddr_text/.ddr_rodata/.ddr_data in a 32-bit little-endian ELF (0 if none)."""
    with open(elf, "rb") as f:
        data = f.read()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        sys.exit("ERROR: %s is not a 32-bit little-endian ELF" % elf)
    e_shoff, = struct.unpack_from("<I", data, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)

    def section(i):
        # name, type, flags, addr, offset, size
        return struct.unpack_from("<IIIIII", data, e_shoff + i * e_shentsize)

    strtab_off = section(e_shstrndx)[4]
    total = 0
    for i in range(e_shnum):
        name_off, _, _, _, _, size = section(i)
        end = data.index(b"\0", strtab_off + name_off)
        if data[strtab_off + name_off:end] in DDR_SECTIONS:
            total += size
    return total


def main():
    ap = argparse.ArgumentParser(description="Sign mcal_tpl.bin into a flashable image")
    ap.add_argument("-i", default=DEFAULT_BIN, help="input .bin (default: %s)" % DEFAULT_BIN)
    ap.add_argument("-o", help="output .img (default: %s.img next to the .bin)" % IMG_NAME)
    ap.add_argument("--elf", help="matching .elf for the DDR check (default: %s next to the .bin)" % ELF_NAME)
    ap.add_argument("--sdk", default=BUNDLED_SDK,
                    help="SDK package/build/build folder (default: ./sdk next to this script)")
    ap.add_argument("--pub", default=os.path.join(DEFAULT_KEY_DIR, "public.pem"),
                    help="SDK RSA public key (default: ./keys/public.pem)")
    ap.add_argument("--prv", default=os.path.join(DEFAULT_KEY_DIR, "private.pem"),
                    help="SDK RSA private key (default: ./keys/private.pem)")
    a = ap.parse_args()

    imgsign = os.path.join(a.sdk, "scripts", "imgsign")
    bin_path = a.i
    img_path = a.o or os.path.join(os.path.dirname(os.path.abspath(bin_path)), IMG_NAME + ".img")
    elf_path = a.elf or os.path.join(os.path.dirname(os.path.abspath(bin_path)), ELF_NAME)

    for path, what in ((bin_path, "input .bin (generate with setup/New-McalTplProject.ps1 and build Debug in SES first)"),
                       (os.path.join(imgsign, "img_sign.py"), "img_sign.py"),
                       (a.pub, "public key (SDK tools/imgsign/public.pem)"),
                       (a.prv, "private key (SDK tools/imgsign/private.pem)")):
        if not os.path.exists(path):
            sys.exit("ERROR: %s not found: %s" % (what, path))

    if os.path.getsize(bin_path) == 0:
        sys.exit("ERROR: %s is empty (0 bytes). Check the build (entry symbol _start, vectors_tpl.S)." % bin_path)

    if os.path.exists(elf_path):
        if ddr_sections_size(elf_path) > 0:
            sys.exit("ERROR: %s has DDR sections. The .bin must then be ERAM_BIN (8-byte padded) + "
                     "EDDR_BIN and signed with -ddrbin; this script does not handle that." % elf_path)
    else:
        print("note: %s not found, DDR section check skipped" % elf_path)

    sys.path.insert(0, imgsign)
    import img_sign

    flash_type, flash_buswidth = img_sign.get_flash_info(SBL_FLASH)
    ok = img_sign.do_img(bin_path, a.pub, a.prv, img_path, CAPABILITY, PRE_IMG_SIZE, 0,
                         None, flash_type, flash_buswidth)
    if not ok:
        sys.exit("ERROR: signing failed")

    print("input : %s (%d bytes)" % (bin_path, os.path.getsize(bin_path)))
    print("output: %s (%d bytes)" % (img_path, os.path.getsize(img_path)))
    print("flash=%s x%s, capability=0x%x, pre_img_size=0x%x"
          % (flash_type, flash_buswidth, CAPABILITY, PRE_IMG_SIZE))


if __name__ == "__main__":
    main()
