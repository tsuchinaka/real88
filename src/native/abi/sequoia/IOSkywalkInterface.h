// SPDX-License-Identifier: ISC
// GENERATED from Sequoia BootKernelExtensions.kc (macOS 15.8.5 build 24H350, xnu-11417.140.69.714.21~3).
// IOSkywalkInterface : IOService, instance size 0xb0 (176 bytes), vtable slots 2..283.
#pragma once
#include <IOKit/IOService.h>
#include <IOKit/IOReturn.h>
#include <stdint.h>

struct ether_addr;
struct __mbuf;

class IOSkywalkInterface : public IOService {
    OSDeclareAbstractStructors(IOSkywalkInterface)

public:
    // overrides of inherited virtuals
    /* 20 */ virtual void free() override;
    /* 75 */ virtual bool init(OSDictionary* a1) override;
    /* 130 */ virtual bool willTerminate(IOService* a1, uint32_t a2) override;
    /* 131 */ virtual bool didTerminate(IOService* a1, uint32_t a2, bool* a3) override;
    /* 191 */ virtual bool handleOpen(IOService* a1, uint32_t a2, void* a3) override;
    /* 192 */ virtual void handleClose(IOService* a1, uint32_t a2) override;
    /* 193 */ virtual bool handleIsOpen(IOService const* a1) const override;

    // new virtuals, slots 268..283
    /* 268 */ virtual IOReturn enable(uint32_t a1) = 0;
    /* 269 */ virtual IOReturn disable(uint32_t a1) = 0;
    /* 270 */ virtual IOReturn clientConnectWithTask(task* a1, IOService* a2, uint32_t a3);
    /* 271 */ virtual IOReturn clientDisconnect(IOService* a1, uint32_t a2);
    /* 272 */ virtual bool isTerminating();
    /* 273 */ virtual void _RESERVEDIOSkywalkInterface0();
    /* 274 */ virtual void _RESERVEDIOSkywalkInterface1();
    /* 275 */ virtual void _RESERVEDIOSkywalkInterface2();
    /* 276 */ virtual void _RESERVEDIOSkywalkInterface3();
    /* 277 */ virtual void _RESERVEDIOSkywalkInterface4();
    /* 278 */ virtual void _RESERVEDIOSkywalkInterface5();
    /* 279 */ virtual void _RESERVEDIOSkywalkInterface6();
    /* 280 */ virtual void _RESERVEDIOSkywalkInterface7();
    /* 281 */ virtual void _RESERVEDIOSkywalkInterface8();
    /* 282 */ virtual void _RESERVEDIOSkywalkInterface9();
    /* 283 */ virtual void _RESERVEDIOSkywalkInterface10();

protected:
    uint8_t iOSkywalkInterfaceOpaque[0xb0 - sizeof(IOService)];
};
static_assert(sizeof(IOSkywalkInterface) == 0xb0, "IOSkywalkInterface must be 0xb0 bytes (24H350)");
