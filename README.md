# PowerLimits

A macOS driver for the ASUS ZenBook Pro Duo 15 OLED UX582LR. It sets the processor's power limits for the fan mode, as Windows does. It attaches to [FanControl](https://github.com/magnaprog/FanControl) and follows its mode. `PowerSustained` and `PowerBurst` show the limits in watts.

> [!WARNING]
> It changes the power limits of the processor. Do not use it on another model.

Windows sets the processor's power limits together with the fan mode, from a thermal table in the BIOS (`IETM.GDDV`). macOS does not read that table, so the processor stayed at the 45 W the BIOS starts with, even for short bursts. The driver sets the limits whenever it reads or changes the fan mode, and again after wake. At the start the 45 W stay until a program asks for the mode. With 51 W and 80 W from the start the desktop was ready 3 to 5 seconds sooner, but the fans then reached 5200 to 5600 RPM in three of three starts.

| Mode | Sustained | Burst | Sustained range in the table |
|---|---|---|---|
| Quiet | 35 W | 45 W | 20 to 35 W |
| Standard | 51 W | 80 W | 51 to 80 W |
| Performance, full speed | 100 W | 135 W | 100 to 107 W |

Windows lowers the sustained limit inside its range as the case warms up. The driver uses one value per mode: the lower end, except in Quiet, where 20 W would leave a full load at 2.1 GHz. The table has no separate values for battery power, so the driver has none either. The processor still slows itself down at 92 C.

Measured with all cores busy and the laptop already warm:

- A fixed amount of work took 1.95 to 1.98 seconds at 45 W and 1.83 to 1.87 seconds with the new Standard limits, about 6% less.
- At 45 W the clock fell from 3.54 to 3.40 GHz. In a trial with 80 W for both limits, the first three seconds ran at 61.9 W and 3.94 GHz. After 18 seconds heat held the processor at 48.5 W.
- In Quiet the processor used 45 W at first and 39 W after 55 seconds, at 92 C.

These numbers are for the i9-10980HK. The table has lower ones for the i7 models: from 46 W in Standard and from 70 W in Performance. Change `Watts` in `limitPower()` for those. The driver writes nothing if the processor is not a 45 W model or if its limits are locked.

## Install

The built driver is part of the [UX582 EFI](https://github.com/magnaprog/ASUS-ZenBook-Pro-Duo-15-OLED-UX582-Hackintosh). To use it in another EFI for this laptop:

1. Put `PowerLimits.kext` into `EFI/OC/Kexts`.
2. Add it to `Kernel > Add` in `config.plist`, after [FanControl](https://github.com/magnaprog/FanControl), which it needs, with `MinKernel` 22.0.0 and `MaxKernel` 25.99.99.

It runs on macOS Tahoe 26.7.5 with BIOS 305. On Ventura only an earlier version was tried. macOS 14 and 15 are untested.

## Build

Get [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK) and Apple's command line tools, then run:

```sh
SDK=/path/to/MacKernelSDK bash build.sh
```

## License

[GNU GPL v3](LICENSE)
