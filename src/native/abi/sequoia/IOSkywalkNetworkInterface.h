// SPDX-License-Identifier: ISC
// GENERATED from Sequoia BootKernelExtensions.kc (macOS 15.8.5 build 24H350, xnu-11417.140.69.714.21~3).
// IOSkywalkNetworkInterface : IOSkywalkInterface, instance size 0xd0 (208 bytes), vtable slots 2..333.
#pragma once
#include "IOSkywalkInterface.h"
#include <IOKit/IOReturn.h>
#include <stdint.h>

struct ether_addr;
struct __mbuf;
class IOSkywalkLogicalLink;
class IOSkywalkPacketBufferPool;
class IOSkywalkPacketQueue;
struct __ifnet;
struct if_link_status;
struct ifdrv;
struct ifnet_init_eparams;
struct sockaddr_dl;

class IOSkywalkNetworkInterface : public IOSkywalkInterface {
    OSDeclareAbstractStructors(IOSkywalkNetworkInterface)

public:
    struct IOSkywalkTSOOptions;   // opaque here
    struct RegistrationInfo;   // opaque here
    // overrides of inherited virtuals
    /* 20 */ virtual void free() override;
    /* 75 */ virtual bool init(OSDictionary* a1) override;
    /* 187 */ virtual void stop(IOService* a1) override;
    /* 246 */ virtual void joinPMtree(IOService* a1) override;
    /* 250 */ virtual IOReturn setAggressiveness(unsigned long a1, unsigned long a2) override;
    /* 268 */ virtual IOReturn enable(uint32_t a1) override;
    /* 269 */ virtual IOReturn disable(uint32_t a1) override;

    // new virtuals, slots 284..333
    /* 284 */ virtual IOReturn registerNetworkInterfaceWithLogicalLink(IOSkywalkNetworkInterface::RegistrationInfo const* a1, IOSkywalkLogicalLink* a2, IOSkywalkPacketBufferPool* a3, IOSkywalkPacketBufferPool* a4, uint32_t a5);
    /* 285 */ virtual IOReturn deregisterLogicalLink();
    /* 286 */ virtual IOReturn initBSDInterfaceParameters(ifnet_init_eparams* a1, sockaddr_dl** a2) = 0;
    /* 287 */ virtual IOReturn prepareBSDInterface(__ifnet* a1, uint32_t a2);
    /* 288 */ virtual IOReturn finalizeBSDInterface(__ifnet* a1, uint32_t a2);
    /* 289 */ virtual __ifnet * getBSDInterface() const;
    /* 290 */ virtual void setBSDName(char const* a1);
    /* 291 */ virtual const char * getBSDName() const;
    /* 292 */ virtual IOReturn processBSDCommand(__ifnet* a1, uint32_t a2, void* a3);
    /* 293 */ virtual IOReturn processInterfaceCommand(ifdrv* a1);
    /* 294 */ virtual IOReturn interfaceAdvisoryEnable(bool a1);
    /* 295 */ virtual void setInterfaceEnable(bool a1);
    /* 296 */ virtual void setRunningState(bool a1);
    /* 297 */ virtual IOReturn handleChosenMedia(uint32_t a1);
    /* 298 */ virtual IOReturn getSupportedMediaArray(uint32_t* a1, uint32_t* a2);
    /* 299 */ virtual IOReturn getPacketTapInfo(uint32_t* a1, uint32_t* a2);
    /* 300 */ virtual IOReturn getUnsentDataByteCount(uint32_t* a1, uint32_t* a2, uint32_t a3) const;
    /* 301 */ virtual IOReturn getSupportedWakeFlags(uint32_t* a1);
    /* 302 */ virtual IOReturn enableNetworkWake(uint32_t a1);
    /* 303 */ virtual IOReturn calculateRingSizeForQueue(IOSkywalkPacketQueue const* a1, uint32_t* a2) const;
    /* 304 */ virtual uint32_t getMaxTransferUnit();
    /* 305 */ virtual void setMaxTransferUnit(uint32_t a1);
    /* 306 */ virtual uint32_t getMinPacketSize();
    /* 307 */ virtual uint32_t getHardwareAssists();
    /* 308 */ virtual void setHardwareAssists(uint32_t a1, uint32_t a2);
    /* 309 */ virtual uint32_t getInterfaceFamily();
    /* 310 */ virtual uint32_t getInterfaceSubFamily();
    /* 311 */ virtual uint32_t getInitialMedia();
    /* 312 */ virtual uint32_t getFeatureFlags();
    /* 313 */ virtual uint32_t getTxDataOffset();
    /* 314 */ virtual IOReturn captureInterfaceState(uint32_t a1);
    /* 315 */ virtual IOReturn restoreInterfaceState(uint32_t a1);
    /* 316 */ virtual IOReturn setMTU(uint32_t a1);
    /* 317 */ virtual IOReturn bpfTap(uint32_t a1, uint32_t a2);
    /* 318 */ virtual const char * getBSDNamePrefix();
    /* 319 */ virtual uint32_t getBSDUnitNumber();
    /* 320 */ virtual const char * classNameOverride();
    /* 321 */ virtual IOReturn deferBSDAttach(bool a1);
    /* 322 */ virtual IOReturn reportDetailedLinkStatus(if_link_status const* a1);
    /* 323 */ virtual IOReturn getTSOOptions(IOSkywalkNetworkInterface::IOSkywalkTSOOptions* a1);
    /* 324 */ virtual void _RESERVEDIOSkywalkNetworkInterface0();
    /* 325 */ virtual void _RESERVEDIOSkywalkNetworkInterface1();
    /* 326 */ virtual void _RESERVEDIOSkywalkNetworkInterface2();
    /* 327 */ virtual void _RESERVEDIOSkywalkNetworkInterface3();
    /* 328 */ virtual void _RESERVEDIOSkywalkNetworkInterface4();
    /* 329 */ virtual void _RESERVEDIOSkywalkNetworkInterface5();
    /* 330 */ virtual void _RESERVEDIOSkywalkNetworkInterface6();
    /* 331 */ virtual void _RESERVEDIOSkywalkNetworkInterface7();
    /* 332 */ virtual void _RESERVEDIOSkywalkNetworkInterface8();
    /* 333 */ virtual void _RESERVEDIOSkywalkNetworkInterface9();

protected:
    uint8_t iOSkywalkNetworkInterfaceOpaque[0xd0 - sizeof(IOSkywalkInterface)];
};
static_assert(sizeof(IOSkywalkNetworkInterface) == 0xd0, "IOSkywalkNetworkInterface must be 0xd0 bytes (24H350)");
