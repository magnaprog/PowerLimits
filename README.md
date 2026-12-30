<img src="images/icon.svg" width="128" height="128" alt="PowerLimits icon">

# PowerLimits

A macOS driver for the ASUS ZenBook Pro Duo 15 OLED UX582LR. It sets the processor's power limits for the fan mode, as Windows does. It needs [FanControl](https://github.com/magnaprog/FanControl) and follows its mode.

> [!WARNING]
> It changes the power limits of the processor. Do not use it on another model.

| Mode | Sustained | Burst | Sustained range in the table |
|---|---|---|---|
| Quiet | 35 W | 45 W | 20 to 35 W |
| Standard | 51 W | 80 W | 51 to 80 W |
| Performance, full speed | 100 W | 135 W | 100 to 107 W |

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="images/power-limits-dark.svg">
  <img alt="Sustained and burst power limits in watts: Quiet 35 and 45, Standard 51 and 80, Performance and full speed 100 and 135. Without the driver both are 45." src="images/power-limits.svg">
</picture>

The numbers come from a thermal table in the BIOS (`IETM.GDDV`), which macOS does not read. Without the driver the processor stays at 45 W, even for short bursts. `PowerSustained` and `PowerBurst` show the limits in watts.

- The driver sets the limits when it reads or changes the fan mode, and again after wake. After a start the 45 W stay until a program asks for the mode.
- Windows lowers the sustained limit inside its range as the case warms up. The driver uses the lower end, except in Quiet, where 20 W would leave a full load at 2.1 GHz.
- The table has no separate values for battery power, so the driver has none either.
- The processor still slows itself down at 92 C. With all cores busy on a warm laptop, Standard did a fixed amount of work in about 6% less time than 45 W.
- The values are for the i9-10980HK. The table has lower ones for the i7 models: from 46 W in Standard and from 70 W in Performance. Change `Watts` in `limitPower()` for those.
- The driver writes nothing if the processor is not a 45 W model or if its limits are locked.

## Install

The driver is part of the [UX582 EFI](https://github.com/magnaprog/ASUS-ZenBook-Pro-Duo-15-OLED-UX582-Hackintosh). To use it in another EFI for this laptop, put `PowerLimits.kext` into `EFI/OC/Kexts` and add it to `Kernel > Add` in `config.plist`, after FanControl, with `MinKernel` 22.0.0 and `MaxKernel` 25.99.99.

Tested on macOS Tahoe 26.7.5 with BIOS 305. On Ventura only an earlier version was tried. macOS 14 and 15 are untested.

## Build

Get [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK) and Apple's command line tools, then run:

```sh
SDK=/path/to/MacKernelSDK bash build.sh
```

## License and disclaimer

Copyright (c) 2026 Kevin Lee.

[GNU GPL v3](LICENSE), without any warranty. You use it at your own risk. This is an independent project, which ASUS, Intel, and Apple did not make or approve.
