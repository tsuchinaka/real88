// SPDX-License-Identifier: ISC
// GENERATED from Sequoia BootKernelExtensions.kc (macOS 15.8.5 build 24H350, xnu-11417.140.69.714.21~3).
// IO80211SkywalkInterface : IOSkywalkEthernetInterface, instance size 0x118 (280 bytes), vtable slots 2..461.
#pragma once
#include "IOSkywalkEthernetInterface.h"
#include <IOKit/IOReturn.h>
#include <stdint.h>

struct ether_addr;
struct __mbuf;
class CCLogStream;
class IO80211APIUserClient;
class IO80211Controller;
class IO80211FlowQueue;
class IO80211FlowQueueHash;
class IO80211NetworkPacket;
class IO80211Peer;
class IO80211PeerManager;
class IO80211ScanManager;
class IO80211WorkQueue;
class IOSkywalkPacketBufferPool;
class IOSkywalkPacketQueue;
class IOSkywalkRxCompletionQueue;
class IOSkywalkTxCompletionQueue;
class IOSkywalkTxSubmissionQueue;
class OSSymbol;
struct PacketSkywalkScratch;
struct TxCompletionEnqueueStats;
struct TxSubmissionDequeueStats;
struct __ifnet;
struct __va_list_tag;
struct apple80211_ManagementInformationBasedot11_counters;
struct apple80211_cca_report;
struct apple80211_channel;
struct apple80211_chip_counters_rx;
struct apple80211_chip_counters_tx;
struct apple80211_chip_error_counters_tx;
struct apple80211_data_path_interface_stats;
struct apple80211_data_path_peer_stats;
struct apple80211_debug_command;
struct apple80211_frame_counters;
struct apple80211_infra_specific_stats;
struct apple80211_interface_availability;
struct apple80211_latency_all_ac;
struct apple80211_lqm_summary;
struct apple80211_scan_data;
struct apple80211_stat_report;
struct ether_header;
struct ifnet_init_eparams;
struct packet_info_tag;
struct sockaddr_dl;
struct userPrintCtx;
#ifndef IO80211_ENUM_IO80211LinkState
#define IO80211_ENUM_IO80211LinkState
enum IO80211LinkState : uint32_t {};
#endif
#ifndef IO80211_ENUM_apple80211_wme_ac
#define IO80211_ENUM_apple80211_wme_ac
enum apple80211_wme_ac : uint32_t {};
#endif

class IO80211SkywalkInterface : public IOSkywalkEthernetInterface {
    OSDeclareDefaultStructors(IO80211SkywalkInterface)

public:
    // overrides of inherited virtuals
    /* 19 */ virtual bool init() override;
    /* 20 */ virtual void free() override;
    /* 135 */ virtual IOReturn configureReport(IOReportChannelList* a1, uint32_t a2, void* a3, void* a4) override;
    /* 136 */ virtual IOReturn updateReport(IOReportChannelList* a1, uint32_t a2, void* a3, void* a4) override;
    /* 186 */ virtual bool start(IOService* a1) override;
    /* 187 */ virtual void stop(IOService* a1) override;
    /* 240 */ virtual IOReturn newUserClient(task* a1, void* a2, uint32_t a3, OSDictionary* a4, IOUserClient** a5) override;
    /* 242 */ virtual const char * stringFromReturn(int a1) override;
    /* 243 */ virtual int errnoFromReturn(int a1) override;
    /* 255 */ virtual IOReturn setPowerState(unsigned long a1, IOService* a2) override;
    /* 256 */ virtual unsigned long maxCapabilityForDomainState(unsigned long a1) override;
    /* 257 */ virtual unsigned long initialPowerStateForDomainState(unsigned long a1) override;
    /* 268 */ virtual IOReturn enable(uint32_t a1) override;
    /* 269 */ virtual IOReturn disable(uint32_t a1) override;
    /* 286 */ virtual IOReturn initBSDInterfaceParameters(ifnet_init_eparams* a1, sockaddr_dl** a2) override;
    /* 287 */ virtual IOReturn prepareBSDInterface(__ifnet* a1, uint32_t a2) override;
    /* 292 */ virtual IOReturn processBSDCommand(__ifnet* a1, uint32_t a2, void* a3) override;
    /* 295 */ virtual void setInterfaceEnable(bool a1) override;
    /* 296 */ virtual void setRunningState(bool a1) override;
    /* 297 */ virtual IOReturn handleChosenMedia(uint32_t a1) override;
    /* 298 */ virtual IOReturn getSupportedMediaArray(uint32_t* a1, uint32_t* a2) override;
    /* 312 */ virtual uint32_t getFeatureFlags() override;
    /* 320 */ virtual const char * classNameOverride() override;
    /* 334 */ virtual IOReturn getHardwareAddress(ether_addr* a1) override;
    /* 335 */ virtual IOReturn setHardwareAddress(ether_addr* a1) override;
    /* 340 */ virtual void setPromiscuousModeEnable(bool a1, uint32_t a2) override;

    // new virtuals, slots 354..461
    /* 354 */ virtual IO80211PeerManager * createPeerManager();
    /* 355 */ virtual IO80211Peer * createPeer(uint8_t const* a1, IO80211PeerManager* a2);
    /* 356 */ virtual IOReturn postMessage(uint32_t a1, void* a2, unsigned long a3, bool a4);
    /* 357 */ virtual IOReturn reportDataPathEvents(uint32_t a1, void* a2, unsigned long a3, bool a4);
    /* 358 */ virtual void recordOutputPackets(TxSubmissionDequeueStats* a1, TxSubmissionDequeueStats* a2);
    /* 359 */ virtual void recordOutputPacket(apple80211_wme_ac a1, int a2, int a3);
    /* 360 */ virtual void logTxPacket(IO80211NetworkPacket* a1, PacketSkywalkScratch* a2, apple80211_wme_ac a3, bool a4);
    /* 361 */ virtual void logTxCompletionPacket(IO80211NetworkPacket* a1, PacketSkywalkScratch* a2, uint8_t* a3, apple80211_wme_ac a4, int a5, uint32_t a6, bool a7, bool a8);
    /* 362 */ virtual void recordCompletionPackets(TxCompletionEnqueueStats* a1, TxCompletionEnqueueStats* a2);
    /* 363 */ virtual IOReturn inputPacket(IO80211NetworkPacket* a1, packet_info_tag* a2, ether_header* a3, bool* a4, bool a5);
    /* 364 */ virtual IOReturn forwardInfraRelayPackets(IO80211NetworkPacket* a1, ether_header* a2);
    /* 365 */ virtual void logSkywalkTxReqPacket(IO80211NetworkPacket* a1, PacketSkywalkScratch* a2, uint8_t* a3, apple80211_wme_ac a4, bool a5);
    /* 366 */ virtual IOReturn pendingPackets(uint8_t a1);
    /* 367 */ virtual IOReturn packetSpace(uint8_t a1);
    /* 368 */ virtual bool isChipInterfaceReady();
    /* 369 */ virtual bool isDebounceOnGoing();
    /* 370 */ virtual bool setLinkState(IO80211LinkState a1, uint32_t a2, bool a3, uint32_t a4);
    /* 371 */ virtual uint32_t linkState();
    /* 372 */ virtual IOReturn setScanningState(uint32_t a1, bool a2, apple80211_scan_data* a3, int a4);
    /* 373 */ virtual void setDataPathState(bool a1);
    /* 374 */ virtual IO80211ScanManager * getScanManager();
    /* 375 */ virtual IO80211Controller * getController();
    /* 376 */ virtual void updateLinkParameters(apple80211_interface_availability* a1);
    /* 377 */ virtual void updateInterfaceCoexRiskPct(uint64_t a1);
    /* 378 */ virtual IOReturn setLQM(uint64_t a1);
    /* 379 */ virtual void updateLinkStatus();
    /* 380 */ virtual void updateLinkStatusGated();
    /* 381 */ virtual void setInterfaceExtendedCCA(apple80211_channel a1, apple80211_cca_report* a2);
    /* 382 */ virtual void setInterfaceCCA(apple80211_channel a1, int a2);
    /* 383 */ virtual void setInterfaceNF(apple80211_channel a1, long long a2);
    /* 384 */ virtual void setInterfaceOFDMDesense(apple80211_channel a1, long long a2);
    /* 385 */ virtual IOReturn removePacketQueue(IO80211FlowQueueHash* a1);
    /* 386 */ virtual void setDebugFlags(uint64_t a1, uint32_t a2);
    /* 387 */ virtual uint32_t debugFlags();
    /* 388 */ virtual void setInterfaceChipCounters(apple80211_stat_report* a1, apple80211_chip_counters_tx* a2, apple80211_chip_error_counters_tx* a3, apple80211_chip_counters_rx* a4);
    /* 389 */ virtual void setInterfaceMIBdot11(apple80211_stat_report* a1, apple80211_ManagementInformationBasedot11_counters* a2);
    /* 390 */ virtual void setFrameStats(apple80211_stat_report* a1, apple80211_frame_counters* a2);
    /* 391 */ virtual void setInfraSpecificFrameStats(apple80211_stat_report* a1, apple80211_infra_specific_stats* a2);
    /* 392 */ virtual IOReturn getWmeTxCounters(uint64_t* a1);
    /* 393 */ virtual void setPeerManagerLogFlag(uint32_t a1, uint32_t a2, uint32_t a3);
    /* 394 */ virtual bool setWoWEnabled(bool a1);
    /* 395 */ virtual bool wowEnabled();
    /* 396 */ virtual IOReturn printDataPath(userPrintCtx* a1);
    /* 397 */ virtual uint32_t getDataQueueDepth();
    /* 398 */ virtual IO80211FlowQueue * findOrCreateFlowQueue(IO80211FlowQueueHash a1);
    /* 399 */ virtual IO80211FlowQueue * findOrCreateFlowQueueWithCache(IO80211FlowQueueHash a1, bool* a2);
    /* 400 */ virtual IO80211FlowQueue * findExistingFlowQueue(IO80211FlowQueueHash a1);
    /* 401 */ virtual IOReturn removePacketQueue(IO80211FlowQueueHash const* a1);
    /* 402 */ virtual void flushPacketQueues();
    /* 403 */ virtual IOReturn cachePeer(ether_addr* a1, uint32_t* a2);
    /* 404 */ virtual bool shouldLog(uint64_t a1);
    /* 405 */ virtual void vlogDebug(uint64_t a1, char const* a2, __va_list_tag* a3);
    /* 406 */ virtual void vlogDebugBPF(uint64_t a1, char const* a2, __va_list_tag* a3);
    /* 407 */ virtual IOReturn createLinkQualityMonitor(IO80211Peer* a1, IOService* a2);
    /* 408 */ virtual IOReturn releaseLinkQualityMonitor(IO80211Peer* a1);
    /* 409 */ virtual IO80211PeerManager * getP2PSkywalkPeerMgr();
    /* 410 */ virtual int isCommandProhibited(int a1);
    /* 411 */ virtual IO80211Peer * findPeer(ether_addr& a1);
    /* 412 */ virtual void setNotificationProperty(OSSymbol const* a1, OSObject const* a2);
    /* 413 */ virtual OSDictionary * getWorkerMatchingDict(OSString* a1);
    /* 414 */ virtual bool init(IOService* a1, ether_addr* a2);
    /* 415 */ virtual bool isInterfaceEnabled();
    /* 416 */ virtual ether_addr * getSelfMacAddr();
    /* 417 */ virtual IOReturn setMacAddress(ether_addr& a1) = 0;
    /* 418 */ virtual IOSkywalkPacketBufferPool * getPacketPool(OSString* a1);
    /* 419 */ virtual CCLogStream * getLogger() const;
    /* 420 */ virtual IOReturn handleSIOCSIFADDR();
    /* 421 */ virtual IOReturn debugHandler(apple80211_debug_command* a1);
    /* 422 */ virtual IOReturn statsDump();
    /* 423 */ virtual IOReturn powerOnNotification();
    /* 424 */ virtual IOReturn powerOffNotification();
    /* 425 */ virtual uint32_t getTxQueueDepth();
    /* 426 */ virtual uint32_t getRxQueueCapacity();
    /* 427 */ virtual void updateRxCounter(uint64_t a1);
    /* 428 */ virtual IOSkywalkPacketQueue * getMultiCastQueue();
    /* 429 */ virtual uint32_t getAssocState();
    /* 430 */ virtual void notifyQueueState(apple80211_wme_ac a1, uint16_t a2);
    /* 431 */ virtual uint16_t getTxHeadroom();
    /* 432 */ virtual IOSkywalkRxCompletionQueue * getRxCompQueue();
    /* 433 */ virtual IOSkywalkTxCompletionQueue * getTxCompQueue();
    /* 434 */ virtual IOSkywalkTxSubmissionQueue * getTxSubQueue(apple80211_wme_ac a1);
    /* 435 */ virtual IOSkywalkPacketBufferPool * getTxPacketPool();
    /* 436 */ virtual IOSkywalkPacketBufferPool * getRxPacketPool();
    /* 437 */ virtual IOReturn enableDatapath();
    /* 438 */ virtual IOReturn disableDatapath();
    /* 439 */ virtual uint8_t getNumTxQueues();
    /* 440 */ virtual IOReturn getLQMSummary(apple80211_lqm_summary* a1);
    /* 441 */ virtual uint32_t getEventPipeSize();
    /* 442 */ virtual IOReturn createEventPipe(IO80211APIUserClient* a1);
    /* 443 */ virtual void destroyEventPipe(IO80211APIUserClient* a1);
    /* 444 */ virtual void setUserBufferInfo(IOMemoryDescriptor* a1, uint64_t a2);
    /* 445 */ virtual IOReturn postMessageIOUC(char const* a1, uint32_t a2, void* a3, unsigned long a4);
    /* 446 */ virtual bool isIOUCPipeOpened();
    /* 447 */ virtual IOMemoryDescriptor * getRingMD(IO80211APIUserClient* a1, uint64_t a2);
    /* 448 */ virtual IOReturn attachPeer(ether_addr* a1);
    /* 449 */ virtual IOReturn detachPeer(ether_addr* a1);
    /* 450 */ virtual void setDebugTrafficReport(bool a1);
    /* 451 */ virtual IOReturn getDataPathInterfaceStats(apple80211_data_path_interface_stats* a1);
    /* 452 */ virtual IOReturn getDataPathPeerStats(apple80211_data_path_peer_stats* a1);
    /* 453 */ virtual IOReturn getLastQueuePacketTime(ether_addr* a1);
    /* 454 */ virtual IOReturn getLastRxUnicastLinkActivityTime(ether_addr* a1);
    /* 455 */ virtual void updateInterfaceDataStats(apple80211_data_path_interface_stats* a1);
    /* 456 */ virtual void updatePeerDataStats(apple80211_data_path_peer_stats* a1);
    /* 457 */ virtual void logTxLatency(uint8_t* a1, uint32_t a2, uint64_t a3);
    /* 458 */ virtual void logRxLatency(uint32_t a1, uint64_t a2);
    /* 459 */ virtual IOReturn getNClearTxRxLatency(apple80211_latency_all_ac* a1, apple80211_latency_all_ac* a2);
    /* 460 */ virtual IOReturn getLastTxTimeStamp(uint64_t& a1);
    /* 461 */ virtual IOReturn getLastRxTimeStamp(uint64_t& a1);

    uint32_t getInterfaceRole();   // exported: __ZN23IO80211SkywalkInterface16getInterfaceRoleEv; compared with 1 by Apple's driver
    void setInterfaceRole(uint32_t role);   // exported: __ZN23IO80211SkywalkInterface16setInterfaceRoleEj; set before start
    uint32_t getInterfaceId();   // exported: __ZN23IO80211SkywalkInterface14getInterfaceIdEv; queue factories take it as ifId
    IO80211WorkQueue* getWorkQueue();   // exported: __ZN23IO80211SkywalkInterface12getWorkQueueEv; the interface's work queue
    void setInterfaceId(uint32_t id);   // exported: __ZN23IO80211SkywalkInterface14setInterfaceIdEj; set before start

protected:
    uint8_t iO80211SkywalkInterfaceOpaque[0x118 - sizeof(IOSkywalkEthernetInterface)];
};
static_assert(sizeof(IO80211SkywalkInterface) == 0x118, "IO80211SkywalkInterface must be 0x118 bytes (24H350)");
