// SPDX-License-Identifier: ISC
// GENERATED from Sequoia BootKernelExtensions.kc (macOS 15.8.5 build 24H350, xnu-11417.140.69.714.21~3).
// IO80211CommandGate : OSObject, instance size 0x18 (24 bytes), vtable slots 2..42.
#pragma once
#include <libkern/c++/OSObject.h>
#include <IOKit/IOReturn.h>
#include <stdint.h>

struct ether_addr;
struct __mbuf;
class IO80211WorkQueue;
struct block_pointer;

class IO80211CommandGate : public OSObject {
    OSDeclareDefaultStructors(IO80211CommandGate)

public:
    // overrides of inherited virtuals
    /* 20 */ virtual void free() override;

    // new virtuals, slots 37..42
    /* 37 */ virtual IOReturn runAction(int (*a1)(OSObject*, void*, void*, void*, void*), void* a2, void* a3, void* a4, void* a5);
    /* 38 */ virtual IOReturn runAction(OSObject* a1, int (*a2)(OSObject*, void*, void*, void*, void*), void* a3, void* a4, void* a5, void* a6);
    /* 39 */ virtual IOReturn runActionBlock(int () block_pointer a1);
    /* 40 */ virtual IOReturn commandSleep(void* a1, uint64_t a2);
    /* 41 */ virtual IOReturn commandWakeup(void* a1);
    /* 42 */ virtual IOReturn initWithParams(OSObject* a1, IO80211WorkQueue* a2);

protected:
    uint8_t iO80211CommandGateOpaque[0x18 - sizeof(OSObject)];
};
static_assert(sizeof(IO80211CommandGate) == 0x18, "IO80211CommandGate must be 0x18 bytes (24H350)");
