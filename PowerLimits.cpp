// Copyright (c) 2026 Kevin Lee. Licensed under the GNU GPL v3. See LICENSE.

// Power limits of the processor for each fan mode, as Windows sets them.
#include "Firmware.h"
#include "HostBridge.h"

class UX582PowerLimits : public IOService {
    OSDeclareDefaultStructors(UX582PowerLimits)
    IOMemoryMap *package = nullptr;

    // Windows sets the processor's power limits with the fan mode, from the thermal table in the BIOS (IETM.GDDV). macOS has
    // nothing for that and stays at the 45 W the BIOS starts with, for bursts too. The table gives a range for the sustained
    // limit, which Windows lowers as the case warms: 51 to 80, 20 to 35 and 100 to 107 W. These are the warm ends, except in
    // Quiet, where 20 W leaves a full load at 2.1 GHz. The processor still slows itself down at 92 C.
    void limitPower(uint32_t mode) {
        static constexpr uint32_t Watts[][2] = { { 51, 80 }, { 35, 45 }, { 100, 135 } }; // sustained and burst, i9-10980HK
        static constexpr uint32_t Design = 0, Units = 0x08, Limits = 0x70, Field = 0x7FFF;
        const IOVirtualAddress base = package->getVirtualAddress();
        auto &limits = *reinterpret_cast<volatile uint64_t *>(base + Limits);
        const uint64_t now = limits;
        // Only a 45 W processor that counts in eighths of a watt, with limits that are not locked.
        if ((*reinterpret_cast<volatile uint32_t *>(base + Units) & 0xF) != 3 || now >> 63 ||
            (*reinterpret_cast<volatile uint32_t *>(base + Design) & Field) != 45 * 8) return;
        const uint64_t wanted = (now & ~(uint64_t(Field) << 32 | Field)) | uint64_t(Watts[mode][1] * 8) << 32 | Watts[mode][0] * 8;
        if (now != wanted) limits = wanted;
        const uint64_t set = limits;
        setProperty("PowerSustained", (set & Field) / 8, 32); // W
        setProperty("PowerBurst", (set >> 32 & Field) / 8, 32);
    }

public:
    bool start(IOService *provider) override {
        if (!IOService::start(provider)) return false;
        // At the start the devices on the bus can appear two seconds after the fan driver.
        auto name = nameMatching("MCHC");
        auto service = name ? waitForMatchingService(name, 5000000000ULL) : nullptr;
        OSSafeReleaseNULL(name);
        auto bridge = OSDynamicCast(IOPCIDevice, service);
        package = bridge ? mapPackage(bridge) : nullptr;
        OSSafeReleaseNULL(service);
        if (!package) {
            IOService::stop(provider);
            return false;
        }
        registerService();
        return true;
    }
    void free() override {
        OSSafeReleaseNULL(package);
        IOService::free();
    }
    // From FanControl, whenever it reads or changes the mode.
    IOReturn message(UInt32 type, IOService *provider, void *argument) override {
        if (type != ModeNotice) return IOService::message(type, provider, argument);
        const auto mode = reinterpret_cast<uintptr_t>(argument);
        if (mode <= 2) limitPower(static_cast<uint32_t>(mode));
        return kIOReturnSuccess;
    }
};
OSDefineMetaClassAndStructors(UX582PowerLimits, IOService)
