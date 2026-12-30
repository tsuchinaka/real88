// SPDX-License-Identifier: ISC
// GENERATED from Sequoia BootKernelExtensions.kc (macOS 15.8.5 build 24H350, xnu-11417.140.69.714.21~3).
// IO80211WorkQueue : IOWorkLoop, instance size 0x50 (80 bytes), vtable slots 2..66.
#pragma once
#include <IOKit/IOWorkLoop.h>
#include <IOKit/IOReturn.h>
#include <stdint.h>

struct ether_addr;
struct __mbuf;

class IO80211WorkQueue : public IOWorkLoop {
    OSDeclareDefaultStructors(IO80211WorkQueue)

public:
    // overrides of inherited virtuals
    /* 39 */ virtual IOThread getThread() const override;
    /* 46 */ virtual void enableAllInterrupts() const override;
    /* 47 */ virtual void disableAllInterrupts() const override;
    /* 54 */ virtual IOReturn runAction(int (*a1)(OSObject*, void*, void*, void*, void*), OSObject* a2, void* a3, void* a4, void* a5, void* a6) override;

    // new virtuals, slots 65..66
    /* 65 */ virtual IOReturn commandSleep(void* a1, uint64_t a2);
    /* 66 */ virtual IOReturn commandWakeup(void* a1);

    static IO80211WorkQueue *workQueue();   // exported: __ZN16IO80211WorkQueue9workQueueEv; factory; runs the virtual init

protected:
    uint8_t iO80211WorkQueueOpaque[0x50 - sizeof(IOWorkLoop)];
};
static_assert(sizeof(IO80211WorkQueue) == 0x50, "IO80211WorkQueue must be 0x50 bytes (24H350)");
