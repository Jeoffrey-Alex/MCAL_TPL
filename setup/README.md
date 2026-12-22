# mcal_tpl SEGGER project setup

The repository holds only source files. `New-McalTplProject.ps1` generates the SEGGER
Embedded Studio project (`mcal_tpl.emProject`) that builds them into `mcal_tpl.bin`
for the M57 safety island R5 (MCAL + Trampoline + novCamPerception CDD).

## Prerequisites

1. **SEGGER Embedded Studio** (tested with 8.30c). It is used as the IDE only:
   the project calls an external compiler, so no SEGGER compiler license is needed to build.
2. **Linaro GCC 7.5.0, arm-linux-gnueabi, Windows host**
   - Package: `gcc-linaro-7.5.0-2019.12-i686-mingw32_arm-linux-gnueabi.tar.xz`
   - From the Linaro release archive (releases.linaro.org, `components/toolchain/binaries/7.5-2019.12/arm-linux-gnueabi/`)
   - Unpack anywhere. No installer, no admin rights.
3. **Windows PowerShell 5.1** (built into Windows 10/11).

## Generate the project

From the repository root:

```powershell
powershell -ExecutionPolicy Bypass -File setup\New-McalTplProject.ps1 -Toolchain "C:\tools\gcc-linaro-7.5.0-2019.12-i686-mingw32_arm-linux-gnueabi"
```

`-Toolchain` is the folder that contains `bin\` and `lib\`.

The script:

1. checks that the folder is a Linaro GCC 7.5.0 arm-linux-gnueabi toolchain,
2. fills in `setup\mcal_tpl.emProject.in` (repository paths, toolchain path),
3. checks that every source file in the project exists in the repository,
4. writes `segger\mcal_tpl.emProject` (the `segger\` folder ignores itself in git).

Options:

| Option | Meaning |
|---|---|
| `-OutDir <folder>` | Generate somewhere else (default `<repo>\segger`) |
| `-Force` | Overwrite an existing generated project |
| `-Build` | Also build Debug from the command line with `emBuild.exe` |
| `-SesDir <folder>` | SEGGER Embedded Studio folder for `-Build` (default: newest under Program Files\SEGGER) |

## Build

Open `segger\mcal_tpl.emProject` in SEGGER Embedded Studio, select the **Debug**
configuration and build. Output:

```
segger\Output\Debug\Exe\mcal_tpl.elf
segger\Output\Debug\Exe\mcal_tpl.bin
```

To flash, sign `mcal_tpl.bin` with `tools\make_img.py` (see `tools\`). The signing keys are not in the repository.

## Notes

- Only the **Debug** configuration has a link step.
- Trampoline's generated files (`app\app\`) are committed, so goil is not needed unless `app\app.oil` changes.
- If the toolchain moves, run the script again with `-Force`.
