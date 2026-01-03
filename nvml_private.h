#pragma once

#include <stdarg.h>

#define NVML_NO_UNVERSIONED_FUNC_DEFS

#include "./nvml.h"

struct nvmlErrorString_params
{
    nvmlReturn_t result;
    const char *errorString;
};

struct nvmlInitWithFlags_params
{
    unsigned int flags;
    nvmlReturn_t _result;
};

struct nvmlSystemGetDriverVersion_params
{
    char *version;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlSystemGetNVMLVersion_params
{
    char *version;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlSystemGetCudaDriverVersion_params
{
    int *cudaDriverVersion;
    nvmlReturn_t _result;
};

struct nvmlSystemGetCudaDriverVersion_v2_params
{
    int *cudaDriverVersion;
    nvmlReturn_t _result;
};

struct nvmlSystemGetProcessName_params
{
    unsigned int pid;
    char *name;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlSystemGetHicVersion_params
{
    unsigned int *hwbcCount;
    nvmlHwbcEntry_t *hwbcEntries;
    nvmlReturn_t _result;
};

struct nvmlSystemGetDriverBranch_params
{
    nvmlSystemDriverBranchInfo_t *branchInfo;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlUnitGetCount_params
{
    unsigned int *unitCount;
    nvmlReturn_t _result;
};

struct nvmlUnitGetHandleByIndex_params
{
    unsigned int index;
    nvmlUnit_t *unit;
    nvmlReturn_t _result;
};

struct nvmlUnitGetUnitInfo_params
{
    nvmlUnit_t unit;
    nvmlUnitInfo_t *info;
    nvmlReturn_t _result;
};

struct nvmlUnitGetLedState_params
{
    nvmlUnit_t unit;
    nvmlLedState_t *state;
    nvmlReturn_t _result;
};

struct nvmlUnitGetPsuInfo_params
{
    nvmlUnit_t unit;
    nvmlPSUInfo_t *psu;
    nvmlReturn_t _result;
};

struct nvmlUnitGetTemperature_params
{
    nvmlUnit_t unit;
    unsigned int type;
    unsigned int *temp;
    nvmlReturn_t _result;
};

struct nvmlUnitGetFanSpeedInfo_params
{
    nvmlUnit_t unit;
    nvmlUnitFanSpeeds_t *fanSpeeds;
    nvmlReturn_t _result;
};

struct nvmlUnitGetDevices_params
{
    nvmlUnit_t unit;
    unsigned int *deviceCount;
    nvmlDevice_t *devices;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCount_v2_params
{
    unsigned int *deviceCount;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetHandleByIndex_v2_params
{
    unsigned int index;
    nvmlDevice_t *device;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetHandleBySerial_params
{
    const char *serial;
    nvmlDevice_t *device;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetHandleByUUID_params
{
    const char *uuid;
    nvmlDevice_t *device;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetHandleByUUIDV_params
{
    const nvmlUUID_t *uuid;
    nvmlDevice_t *device;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetHandleByPciBusId_v2_params
{
    const char *pciBusId;
    nvmlDevice_t *device;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetName_params
{
    nvmlDevice_t device;
    char *name;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetBrand_params
{
    nvmlDevice_t device;
    nvmlBrandType_t *type;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetIndex_params
{
    nvmlDevice_t device;
    unsigned int *index;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSerial_params
{
    nvmlDevice_t device;
    char *serial;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetModuleId_params
{
    nvmlDevice_t device;
    unsigned int *moduleId;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetC2cModeInfoV_params
{
    nvmlDevice_t device;
    nvmlC2cModeInfo_v1_t *c2cModeInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNumaNodeId_params
{
    nvmlDevice_t device;
    unsigned int *node;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetRepairStatus_params
{
    nvmlDevice_t device;
    nvmlRepairStatus_t *repairStatus;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetUnrepairableMemoryFlag_v1_params
{
    nvmlDevice_t device;
    nvmlUnrepairableMemoryStatus_v1_t *unrepairableMemoryStatus;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetP2PStatus_params
{
    nvmlDevice_t device1;
    nvmlDevice_t device2;
    nvmlGpuP2PCapsIndex_t p2pIndex;
    nvmlGpuP2PStatus_t *p2pStatus;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetUUID_params
{
    nvmlDevice_t device;
    char *uuid;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetBoardPartNumber_params
{
    nvmlDevice_t device;
    char* partNumber;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetInforomVersion_params
{
    nvmlDevice_t device;
    nvmlInforomObject_t object;
    char *version;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetInforomImageVersion_params
{
    nvmlDevice_t device;
    char *version;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetInforomConfigurationChecksum_params
{
    nvmlDevice_t device;
    unsigned int *checksum;
    nvmlReturn_t _result;
};

struct nvmlDeviceValidateInforom_params
{
    nvmlDevice_t device;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetLastBBXFlushTime_params
{
    nvmlDevice_t device;
    unsigned long long *timestamp;
    unsigned long *durationUs;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetDisplayMode_params
{
    nvmlDevice_t device;
    nvmlEnableState_t *display;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetDisplayActive_params
{
    nvmlDevice_t device;
    nvmlEnableState_t *isActive;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPciInfoExt_params
{
    nvmlDevice_t device;
    nvmlPciInfoExt_t *pci;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPciInfo_v3_params
{
    nvmlDevice_t device;
    nvmlPciInfo_t *pci;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMaxPcieLinkGeneration_params
{
    nvmlDevice_t device;
    unsigned int *maxLinkGen;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGpuMaxPcieLinkGeneration_params
{
    nvmlDevice_t device;
    unsigned int *maxLinkGenDevice;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMaxPcieLinkWidth_params
{
    nvmlDevice_t device;
    unsigned int *maxLinkWidth;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCurrPcieLinkGeneration_params
{
    nvmlDevice_t device;
    unsigned int *currLinkGen;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCurrPcieLinkWidth_params
{
    nvmlDevice_t device;
    unsigned int *currLinkWidth;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPcieThroughput_params
{
    nvmlDevice_t device;
    nvmlPcieUtilCounter_t counter;
    unsigned int *value;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPcieReplayCounter_params
{
    nvmlDevice_t device;
    unsigned int *value;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetClockInfo_params
{
    nvmlDevice_t device;
    nvmlClockType_t type;
    unsigned int *clock;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMaxClockInfo_params
{
    nvmlDevice_t device;
    nvmlClockType_t type;
    unsigned int *clock;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGpcClkVfOffset_params
{
    nvmlDevice_t device;
    int *offset;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetApplicationsClock_params
{
    nvmlDevice_t device;
    nvmlClockType_t clockType;
    unsigned int *clockMHz;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetDefaultApplicationsClock_params
{
    nvmlDevice_t device;
    nvmlClockType_t clockType;
    unsigned int *clockMHz;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetClock_params
{
    nvmlDevice_t device;
    nvmlClockType_t clockType;
    nvmlClockId_t clockId;
    unsigned int *clockMHz;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMaxCustomerBoostClock_params
{
    nvmlDevice_t device;
    nvmlClockType_t clockType;
    unsigned int *clockMHz;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSupportedMemoryClocks_params
{
    nvmlDevice_t device;
    unsigned int *count;
    unsigned int *clocksMHz;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSupportedGraphicsClocks_params
{
    nvmlDevice_t device;
    unsigned int memoryClockMHz;
    unsigned int *count;
    unsigned int *clocksMHz;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetAutoBoostedClocksEnabled_params
{
    nvmlDevice_t device;
    nvmlEnableState_t *isEnabled;
    nvmlEnableState_t *defaultIsEnabled;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetFanSpeed_params
{
    nvmlDevice_t device;
    unsigned int *speed;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetFanSpeed_v2_params
{
    nvmlDevice_t device;
    unsigned int fan;
    unsigned int * speed;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetFanSpeedRPM_params
{
    nvmlDevice_t device;
    nvmlFanSpeedInfo_t *fanSpeed;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetTargetFanSpeed_params
{
    nvmlDevice_t device;
    unsigned int fan;
    unsigned int *targetSpeed;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMinMaxFanSpeed_params
{
    nvmlDevice_t device;
    unsigned int * minSpeed;
    unsigned int * maxSpeed;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetFanControlPolicy_v2_params
{
    nvmlDevice_t device;
    unsigned int fan;
    nvmlFanControlPolicy_t *policy;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNumFans_params
{
    nvmlDevice_t device;
    unsigned int *numFans;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetTemperature_params
{
    nvmlDevice_t device;
    nvmlTemperatureSensors_t sensorType;
    unsigned int *temp;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCoolerInfo_params
{
    nvmlDevice_t device;
    nvmlCoolerInfo_t *coolerInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetTemperatureV_params
{
    nvmlDevice_t device;
    nvmlTemperature_t *temperature;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetTemperatureThreshold_params
{
    nvmlDevice_t device;
    nvmlTemperatureThresholds_t thresholdType;
    unsigned int *temp;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMarginTemperature_params
{
    nvmlDevice_t device;
    nvmlMarginTemperature_t *marginTempInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetThermalSettings_params
{
    nvmlDevice_t device;
    unsigned int sensorIndex;
    nvmlGpuThermalSettings_t *pThermalSettings;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPerformanceState_params
{
    nvmlDevice_t device;
    nvmlPstates_t *pState;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCurrentClocksEventReasons_params
{
    nvmlDevice_t device;
    unsigned long long *clocksEventReasons;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCurrentClocksThrottleReasons_params
{
    nvmlDevice_t device;
    unsigned long long *clocksThrottleReasons;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSupportedClocksEventReasons_params
{
    nvmlDevice_t device;
    unsigned long long *supportedClocksEventReasons;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSupportedClocksThrottleReasons_params
{
    nvmlDevice_t device;
    unsigned long long *supportedClocksThrottleReasons;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPowerState_params
{
    nvmlDevice_t device;
    nvmlPstates_t *pState;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetDynamicPstatesInfo_params
{
    nvmlDevice_t device;
    nvmlGpuDynamicPstatesInfo_t *pDynamicPstatesInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMemClkVfOffset_params
{
    nvmlDevice_t device;
    int *offset;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMinMaxClockOfPState_params
{
    nvmlDevice_t device;
    nvmlClockType_t type;
    nvmlPstates_t pstate;
    unsigned int * minClockMHz;
    unsigned int * maxClockMHz;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSupportedPerformanceStates_params
{
    nvmlDevice_t device;
    nvmlPstates_t *pstates;
    unsigned int size;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGpcClkMinMaxVfOffset_params
{
    nvmlDevice_t device;
    int *minOffset;
    int *maxOffset;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMemClkMinMaxVfOffset_params
{
    nvmlDevice_t device;
    int *minOffset;
    int *maxOffset;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetClockOffsets_params
{
    nvmlDevice_t device;
    nvmlClockOffset_t *info;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetClockOffsets_params
{
    nvmlDevice_t device;
    nvmlClockOffset_t *info;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPerformanceModes_params
{
    nvmlDevice_t device;
    nvmlDevicePerfModes_t *perfModes;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCurrentClockFreqs_params
{
    nvmlDevice_t device;
    nvmlDeviceCurrentClockFreqs_t *currentClockFreqs;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPowerManagementMode_params
{
    nvmlDevice_t device;
    nvmlEnableState_t *mode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPowerManagementLimit_params
{
    nvmlDevice_t device;
    unsigned int *limit;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPowerManagementLimitConstraints_params
{
    nvmlDevice_t device;
    unsigned int *minLimit;
    unsigned int *maxLimit;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPowerManagementDefaultLimit_params
{
    nvmlDevice_t device;
    unsigned int *defaultLimit;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPowerUsage_params
{
    nvmlDevice_t device;
    unsigned int *power;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPowerMizerMode_v1_params
{
    nvmlDevice_t device;
    nvmlDevicePowerMizerModes_v1_t *powerMizerMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetPowerMizerMode_v1_params
{
    nvmlDevice_t device;
    nvmlDevicePowerMizerModes_v1_t *powerMizerMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetTotalEnergyConsumption_params
{
    nvmlDevice_t device;
    unsigned long long *energy;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetEnforcedPowerLimit_params
{
    nvmlDevice_t device;
    unsigned int *limit;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGpuOperationMode_params
{
    nvmlDevice_t device;
    nvmlGpuOperationMode_t *current;
    nvmlGpuOperationMode_t *pending;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMemoryInfo_params
{
    nvmlDevice_t device;
    nvmlMemory_t *memory;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMemoryInfo_v2_params
{
    nvmlDevice_t device;
    nvmlMemory_v2_t *memory;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetComputeMode_params
{
    nvmlDevice_t device;
    nvmlComputeMode_t *mode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCudaComputeCapability_params
{
    nvmlDevice_t device;
    int *major;
    int *minor;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetDramEncryptionMode_params
{
    nvmlDevice_t device;
    nvmlDramEncryptionInfo_t *current;
    nvmlDramEncryptionInfo_t *pending;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetDramEncryptionMode_params
{
    nvmlDevice_t device;
    const nvmlDramEncryptionInfo_t *dramEncryption;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetEccMode_params
{
    nvmlDevice_t device;
    nvmlEnableState_t *current;
    nvmlEnableState_t *pending;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetDefaultEccMode_params
{
    nvmlDevice_t device;
    nvmlEnableState_t *defaultMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetBoardId_params
{
    nvmlDevice_t device;
    unsigned int *boardId;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMultiGpuBoard_params
{
    nvmlDevice_t device;
    unsigned int *multiGpuBool;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetTotalEccErrors_params
{
    nvmlDevice_t device;
    nvmlMemoryErrorType_t errorType;
    nvmlEccCounterType_t counterType;
    unsigned long long *eccCounts;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetDetailedEccErrors_params
{
    nvmlDevice_t device;
    nvmlMemoryErrorType_t errorType;
    nvmlEccCounterType_t counterType;
    nvmlEccErrorCounts_t *eccCounts;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMemoryErrorCounter_params
{
    nvmlDevice_t device;
    nvmlMemoryErrorType_t errorType;
    nvmlEccCounterType_t counterType;
    nvmlMemoryLocation_t locationType;
    unsigned long long *count;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetUtilizationRates_params
{
    nvmlDevice_t device;
    nvmlUtilization_t *utilization;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetEncoderUtilization_params
{
    nvmlDevice_t device;
    unsigned int *utilization;
    unsigned int *samplingPeriodUs;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetEncoderCapacity_params
{
    nvmlDevice_t device;
    nvmlEncoderType_t encoderQueryType;
    unsigned int *encoderCapacity;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetEncoderStats_params
{
    nvmlDevice_t device;
    unsigned int *sessionCount;
    unsigned int *averageFps;
    unsigned int *averageLatency;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetEncoderSessions_params
{
    nvmlDevice_t device;
    unsigned int *sessionCount;
    nvmlEncoderSessionInfo_t *sessionInfos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetDecoderUtilization_params
{
    nvmlDevice_t device;
    unsigned int *utilization;
    unsigned int *samplingPeriodUs;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetJpgUtilization_params
{
    nvmlDevice_t device;
    unsigned int *utilization;
    unsigned int *samplingPeriodUs;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetOfaUtilization_params
{
    nvmlDevice_t device;
    unsigned int *utilization;
    unsigned int *samplingPeriodUs;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetFBCStats_params
{
    nvmlDevice_t device;
    nvmlFBCStats_t *fbcStats;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetFBCSessions_params
{
    nvmlDevice_t device;
    unsigned int *sessionCount;
    nvmlFBCSessionInfo_t *sessionInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVbiosVersion_params
{
    nvmlDevice_t device;
    char *version;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetBridgeChipInfo_params
{
    nvmlDevice_t device;
    nvmlBridgeChipHierarchy_t *bridgeHierarchy;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetComputeRunningProcesses_v3_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_t *infos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGraphicsRunningProcesses_v3_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_t *infos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMPSComputeRunningProcesses_v3_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_t *infos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetRunningProcessDetailList_params
{
    nvmlDevice_t device;
    nvmlProcessDetailList_t *plist;
    nvmlReturn_t _result;
};

struct nvmlDeviceOnSameBoard_params
{
    nvmlDevice_t device1;
    nvmlDevice_t device2;
    int *onSameBoard;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetAPIRestriction_params
{
    nvmlDevice_t device;
    nvmlRestrictedAPI_t apiType;
    nvmlEnableState_t *isRestricted;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSamples_params
{
    nvmlDevice_t device;
    nvmlSamplingType_t type;
    unsigned long long lastSeenTimeStamp;
    nvmlValueType_t *sampleValType;
    unsigned int *sampleCount;
    nvmlSample_t *samples;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetBAR1MemoryInfo_params
{
    nvmlDevice_t device;
    nvmlBAR1Memory_t *bar1Memory;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetViolationStatus_params
{
    nvmlDevice_t device;
    nvmlPerfPolicyType_t perfPolicyType;
    nvmlViolationTime_t *violTime;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetIrqNum_params
{
    nvmlDevice_t device;
    unsigned int *irqNum;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNumGpuCores_params
{
    nvmlDevice_t device;
    unsigned int *numCores;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPowerSource_params
{
    nvmlDevice_t device;
    nvmlPowerSource_t *powerSource;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMemoryBusWidth_params
{
    nvmlDevice_t device;
    unsigned int *busWidth;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPcieLinkMaxSpeed_params
{
    nvmlDevice_t device;
    unsigned int *maxSpeed;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPcieSpeed_params
{
    nvmlDevice_t device;
    unsigned int *pcieSpeed;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetAdaptiveClockInfoStatus_params
{
    nvmlDevice_t device;
    unsigned int *adaptiveClockStatus;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetBusType_params
{
    nvmlDevice_t device;
    nvmlBusType_t *type;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGpuFabricInfo_params
{
    nvmlDevice_t device;
    nvmlGpuFabricInfo_t *gpuFabricInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGpuFabricInfoV_params
{
    nvmlDevice_t device;
    nvmlGpuFabricInfoV_t *gpuFabricInfo;
    nvmlReturn_t _result;
};

struct nvmlSystemGetConfComputeCapabilities_params
{
    nvmlConfComputeSystemCaps_t *capabilities;
    nvmlReturn_t _result;
};

struct nvmlSystemGetConfComputeState_params
{
    nvmlConfComputeSystemState_t *state;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetConfComputeMemSizeInfo_params
{
    nvmlDevice_t device;
    nvmlConfComputeMemSizeInfo_t *memInfo;
    nvmlReturn_t _result;
};

struct nvmlSystemGetConfComputeGpusReadyState_params
{
    unsigned int *isAcceptingWork;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetConfComputeProtectedMemoryUsage_params
{
    nvmlDevice_t device;
    nvmlMemory_t *memory;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetConfComputeGpuCertificate_params
{
    nvmlDevice_t device;
    nvmlConfComputeGpuCertificate_t *gpuCert;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetConfComputeGpuAttestationReport_params
{
    nvmlDevice_t device;
    nvmlConfComputeGpuAttestationReport_t *gpuAtstReport;
    nvmlReturn_t _result;
};

struct nvmlSystemGetConfComputeKeyRotationThresholdInfo_params
{
    nvmlConfComputeGetKeyRotationThresholdInfo_t *pKeyRotationThrInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetConfComputeUnprotectedMemSize_params
{
    nvmlDevice_t device;
    unsigned long long sizeKiB;
    nvmlReturn_t _result;
};

struct nvmlSystemSetConfComputeGpusReadyState_params
{
    unsigned int isAcceptingWork;
    nvmlReturn_t _result;
};

struct nvmlSystemSetConfComputeKeyRotationThresholdInfo_params
{
    nvmlConfComputeSetKeyRotationThresholdInfo_t *pKeyRotationThrInfo;
    nvmlReturn_t _result;
};

struct nvmlSystemGetConfComputeSettings_params
{
    nvmlSystemConfComputeSettings_t *settings;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGspFirmwareVersion_params
{
    nvmlDevice_t device;
    char *version;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGspFirmwareMode_params
{
    nvmlDevice_t device;
    unsigned int *isEnabled;
    unsigned int *defaultMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSramEccErrorStatus_params
{
    nvmlDevice_t device;
    nvmlEccSramErrorStatus_t *status;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetPowerManagementLimit_v2_params
{
    nvmlDevice_t device;
    nvmlPowerValue_v2_t *powerValue;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetAccountingMode_params
{
    nvmlDevice_t device;
    nvmlEnableState_t *mode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetAccountingStats_params
{
    nvmlDevice_t device;
    unsigned int pid;
    nvmlAccountingStats_t *stats;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetAccountingPids_params
{
    nvmlDevice_t device;
    unsigned int *count;
    unsigned int *pids;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetAccountingBufferSize_params
{
    nvmlDevice_t device;
    unsigned int *bufferSize;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetRetiredPages_params
{
    nvmlDevice_t device;
    nvmlPageRetirementCause_t cause;
    unsigned int *pageCount;
    unsigned long long *addresses;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetRetiredPages_v2_params
{
    nvmlDevice_t device;
    nvmlPageRetirementCause_t cause;
    unsigned int *pageCount;
    unsigned long long *addresses;
    unsigned long long *timestamps;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetRetiredPagesPendingStatus_params
{
    nvmlDevice_t device;
    nvmlEnableState_t *isPending;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetRemappedRows_params
{
    nvmlDevice_t device;
    unsigned int *corrRows;
    unsigned int *uncRows;
    unsigned int *isPending;
    unsigned int *failureOccurred;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetRowRemapperHistogram_params
{
    nvmlDevice_t device;
    nvmlRowRemapperHistogramValues_t *values;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetArchitecture_params
{
    nvmlDevice_t device;
    nvmlDeviceArchitecture_t *arch;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetProcessUtilization_params
{
    nvmlDevice_t device;
    nvmlProcessUtilizationSample_t *utilization;
    unsigned int *processSamplesCount;
    unsigned long long lastSeenTimeStamp;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetProcessesUtilizationInfo_params
{
    nvmlDevice_t device;
    nvmlProcessesUtilizationInfo_t *procesesUtilInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPlatformInfo_params
{
    nvmlDevice_t device;
    nvmlPlatformInfo_t *platformInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPdi_params
{
    nvmlDevice_t device;
    nvmlPdi_t *pdi;
    nvmlReturn_t _result;
};

struct nvmlDeviceResetApplicationsClocks_params
{
    nvmlDevice_t device;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetAutoBoostedClocksEnabled_params
{
    nvmlDevice_t device;
    nvmlEnableState_t enabled;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetDefaultFanSpeed_v2_params
{
    nvmlDevice_t device;
    unsigned int fan;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetFanControlPolicy_params
{
    nvmlDevice_t device;
    unsigned int fan;
    nvmlFanControlPolicy_t policy;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetTemperatureThreshold_params
{
    nvmlDevice_t device;
    nvmlTemperatureThresholds_t thresholdType;
    int *temp;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetFanSpeed_v2_params
{
    nvmlDevice_t device;
    unsigned int fan;
    unsigned int speed;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetGpcClkVfOffset_params
{
    nvmlDevice_t device;
    int offset;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetMemClkVfOffset_params
{
    nvmlDevice_t device;
    int offset;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkState_params
{
    nvmlDevice_t device;
    unsigned int link;
    nvmlEnableState_t *isActive;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkVersion_params
{
    nvmlDevice_t device;
    unsigned int link;
    unsigned int *version;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkCapability_params
{
    nvmlDevice_t device;
    unsigned int link;
    nvmlNvLinkCapability_t capability;
    unsigned int *capResult;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkRemotePciInfo_v2_params
{
    nvmlDevice_t device;
    unsigned int link;
    nvmlPciInfo_t *pci;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkErrorCounter_params
{
    nvmlDevice_t device;
    unsigned int link;
    nvmlNvLinkErrorCounter_t counter;
    unsigned long long *counterValue;
    nvmlReturn_t _result;
};

struct nvmlDeviceResetNvLinkErrorCounters_params
{
    nvmlDevice_t device;
    unsigned int link;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetNvLinkUtilizationControl_params
{
    nvmlDevice_t device;
    unsigned int link;
    unsigned int counter;
    nvmlNvLinkUtilizationControl_t *control;
    unsigned int reset;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkUtilizationControl_params
{
    nvmlDevice_t device;
    unsigned int link;
    unsigned int counter;
    nvmlNvLinkUtilizationControl_t *control;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkUtilizationCounter_params
{
    nvmlDevice_t device;
    unsigned int link;
    unsigned int counter;
    unsigned long long *rxcounter;
    unsigned long long *txcounter;
    nvmlReturn_t _result;
};

struct nvmlDeviceFreezeNvLinkUtilizationCounter_params
{
    nvmlDevice_t device;
    unsigned int link;
    unsigned int counter;
    nvmlEnableState_t freeze;
    nvmlReturn_t _result;
};

struct nvmlDeviceResetNvLinkUtilizationCounter_params
{
    nvmlDevice_t device;
    unsigned int link;
    unsigned int counter;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkRemoteDeviceType_params
{
    nvmlDevice_t device;
    unsigned int link;
    nvmlIntNvLinkDeviceType_t *pNvLinkDeviceType;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetNvLinkDeviceLowPowerThreshold_params
{
    nvmlDevice_t device;
    nvmlNvLinkPowerThres_t *info;
    nvmlReturn_t _result;
};

struct nvmlSystemSetNvlinkBwMode_params
{
    unsigned int nvlinkBwMode;
    nvmlReturn_t _result;
};

struct nvmlSystemGetNvlinkBwMode_params
{
    unsigned int *nvlinkBwMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvlinkSupportedBwModes_params
{
    nvmlDevice_t device;
    nvmlNvlinkSupportedBwModes_t *supportedBwMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvlinkBwMode_params
{
    nvmlDevice_t device;
    nvmlNvlinkGetBwMode_t *getBwMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetNvlinkBwMode_params
{
    nvmlDevice_t device;
    nvmlNvlinkSetBwMode_t *setBwMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkInfo_params
{
    nvmlDevice_t device;
    nvmlNvLinkInfo_t *info;
    nvmlReturn_t _result;
};

struct nvmlEventSetCreate_params
{
    nvmlEventSet_t *set;
    nvmlReturn_t _result;
};

struct nvmlEventSetWait_v2_params
{
    nvmlEventSet_t set;
    nvmlEventData_t * data;
    unsigned int timeoutms;
    nvmlReturn_t _result;
};

struct nvmlEventSetFree_params
{
    nvmlEventSet_t set;
    nvmlReturn_t _result;
};

struct nvmlSystemEventSetCreate_params
{
    nvmlSystemEventSetCreateRequest_t *request;
    nvmlReturn_t _result;
};

struct nvmlSystemEventSetFree_params
{
    nvmlSystemEventSetFreeRequest_t *request;
    nvmlReturn_t _result;
};

struct nvmlSystemRegisterEvents_params
{
    nvmlSystemRegisterEventRequest_t *request;
    nvmlReturn_t _result;
};

struct nvmlSystemEventSetWait_params
{
    nvmlSystemEventSetWaitRequest_t *request;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetFieldValues_params
{
    nvmlDevice_t device;
    int valuesCount;
    nvmlFieldValue_t *values;
    nvmlReturn_t _result;
};

struct nvmlDeviceClearFieldValues_params
{
    nvmlDevice_t device;
    int valuesCount;
    nvmlFieldValue_t *values;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVirtualizationMode_params
{
    nvmlDevice_t device;
    nvmlGpuVirtualizationMode_t *pVirtualMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetHostVgpuMode_params
{
    nvmlDevice_t device;
    nvmlHostVgpuMode_t *pHostVgpuMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetVirtualizationMode_params
{
    nvmlDevice_t device;
    nvmlGpuVirtualizationMode_t virtualMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuHeterogeneousMode_params
{
    nvmlDevice_t device;
    nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetVgpuHeterogeneousMode_params
{
    nvmlDevice_t device;
    const nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetPlacementId_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlVgpuPlacementId_t *pPlacement;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuTypeSupportedPlacements_params
{
    nvmlDevice_t device;
    nvmlVgpuTypeId_t vgpuTypeId;
    nvmlVgpuPlacementList_t *pPlacementList;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuTypeCreatablePlacements_params
{
    nvmlDevice_t device;
    nvmlVgpuTypeId_t vgpuTypeId;
    nvmlVgpuPlacementList_t *pPlacementList;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetGspHeapSize_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned long long *gspHeapSize;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetFbReservation_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned long long *fbReservation;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetRuntimeStateSize_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlVgpuRuntimeState_t *pState;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetVgpuCapabilities_params
{
    nvmlDevice_t device;
    nvmlDeviceVgpuCapability_t capability;
    nvmlEnableState_t state;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGridLicensableFeatures_v4_params
{
    nvmlDevice_t device;
    nvmlGridLicensableFeatures_t *pGridLicensableFeatures;
    nvmlReturn_t _result;
};

struct nvmlGetVgpuDriverCapabilities_params
{
    nvmlVgpuDriverCapability_t capability;
    unsigned int *capResult;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuCapabilities_params
{
    nvmlDevice_t device;
    nvmlDeviceVgpuCapability_t capability;
    unsigned int *capResult;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSupportedVgpus_params
{
    nvmlDevice_t device;
    unsigned int *vgpuCount;
    nvmlVgpuTypeId_t *vgpuTypeIds;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCreatableVgpus_params
{
    nvmlDevice_t device;
    unsigned int *vgpuCount;
    nvmlVgpuTypeId_t *vgpuTypeIds;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetClass_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    char *vgpuTypeClass;
    unsigned int *size;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetName_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    char *vgpuTypeName;
    unsigned int *size;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetGpuInstanceProfileId_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned int *gpuInstanceProfileId;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetDeviceID_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned long long *deviceID;
    unsigned long long *subsystemID;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetFramebufferSize_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned long long *fbSize;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetNumDisplayHeads_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned int *numDisplayHeads;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetResolution_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned int displayIndex;
    unsigned int *xdim;
    unsigned int *ydim;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetLicense_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    char *vgpuTypeLicenseString;
    unsigned int size;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetFrameRateLimit_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned int *frameRateLimit;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetMaxInstances_params
{
    nvmlDevice_t device;
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned int *vgpuInstanceCount;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetMaxInstancesPerVm_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    unsigned int *vgpuInstanceCountPerVm;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetBAR1Info_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    nvmlVgpuTypeBar1Info_t *bar1Info;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetActiveVgpus_params
{
    nvmlDevice_t device;
    unsigned int *vgpuCount;
    nvmlVgpuInstance_t *vgpuInstances;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetVmID_params
{
    nvmlVgpuInstance_t vgpuInstance;
    char *vmId;
    unsigned int size;
    nvmlVgpuVmIdType_t *vmIdType;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetUUID_params
{
    nvmlVgpuInstance_t vgpuInstance;
    char *uuid;
    unsigned int size;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetVmDriverVersion_params
{
    nvmlVgpuInstance_t vgpuInstance;
    char* version;
    unsigned int length;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetFbUsage_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned long long *fbUsage;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetLicenseStatus_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int *licensed;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetType_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlVgpuTypeId_t *vgpuTypeId;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetFrameRateLimit_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int *frameRateLimit;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetEccMode_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlEnableState_t *eccMode;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetEncoderCapacity_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int *encoderCapacity;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceSetEncoderCapacity_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int encoderCapacity;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetEncoderStats_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int *sessionCount;
    unsigned int *averageFps;
    unsigned int *averageLatency;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetEncoderSessions_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int *sessionCount;
    nvmlEncoderSessionInfo_t *sessionInfo;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetFBCStats_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlFBCStats_t *fbcStats;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetFBCSessions_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int *sessionCount;
    nvmlFBCSessionInfo_t *sessionInfo;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetGpuInstanceId_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int *gpuInstanceId;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetGpuPciId_params
{
    nvmlVgpuInstance_t vgpuInstance;
    char *vgpuPciId;
    unsigned int *length;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetCapabilities_params
{
    nvmlVgpuTypeId_t vgpuTypeId;
    nvmlVgpuCapability_t capability;
    unsigned int *capResult;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetMdevUUID_params
{
    nvmlVgpuInstance_t vgpuInstance;
    char *mdevUuid;
    unsigned int size;
    nvmlReturn_t _result;
};

struct nvmlGpuInstanceGetCreatableVgpus_params
{
    nvmlGpuInstance_t gpuInstance;
    nvmlVgpuTypeIdInfo_t *pVgpus;
    nvmlReturn_t _result;
};

struct nvmlVgpuTypeGetMaxInstancesPerGpuInstance_params
{
    nvmlVgpuTypeMaxInstance_t *pMaxInstance;
    nvmlReturn_t _result;
};

struct nvmlGpuInstanceGetActiveVgpus_params
{
    nvmlGpuInstance_t gpuInstance;
    nvmlActiveVgpuInstanceInfo_t *pVgpuInstanceInfo;
    nvmlReturn_t _result;
};

struct nvmlGpuInstanceSetVgpuSchedulerState_params
{
    nvmlGpuInstance_t gpuInstance;
    nvmlVgpuSchedulerState_t *pScheduler;
    nvmlReturn_t _result;
};

struct nvmlGpuInstanceGetVgpuSchedulerState_params
{
    nvmlGpuInstance_t gpuInstance;
    nvmlVgpuSchedulerStateInfo_t *pSchedulerStateInfo;
    nvmlReturn_t _result;
};

struct nvmlGpuInstanceGetVgpuSchedulerLog_params
{
    nvmlGpuInstance_t gpuInstance;
    nvmlVgpuSchedulerLogInfo_t *pSchedulerLogInfo;
    nvmlReturn_t _result;
};

struct nvmlGpuInstanceGetVgpuTypeCreatablePlacements_params
{
    nvmlGpuInstance_t gpuInstance;
    nvmlVgpuCreatablePlacementInfo_t *pCreatablePlacementInfo;
    nvmlReturn_t _result;
};

struct nvmlGpuInstanceGetVgpuHeterogeneousMode_params
{
    nvmlGpuInstance_t gpuInstance;
    nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode;
    nvmlReturn_t _result;
};

struct nvmlGpuInstanceSetVgpuHeterogeneousMode_params
{
    nvmlGpuInstance_t gpuInstance;
    const nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetMetadata_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlVgpuMetadata_t *vgpuMetadata;
    unsigned int *bufferSize;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuMetadata_params
{
    nvmlDevice_t device;
    nvmlVgpuPgpuMetadata_t *pgpuMetadata;
    unsigned int *bufferSize;
    nvmlReturn_t _result;
};

struct nvmlGetVgpuCompatibility_params
{
    nvmlVgpuMetadata_t *vgpuMetadata;
    nvmlVgpuPgpuMetadata_t *pgpuMetadata;
    nvmlVgpuPgpuCompatibility_t *compatibilityInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPgpuMetadataString_params
{
    nvmlDevice_t device;
    char *pgpuMetadata;
    unsigned int *bufferSize;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuSchedulerLog_params
{
    nvmlDevice_t device;
    nvmlVgpuSchedulerLog_t *pSchedulerLog;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuSchedulerState_params
{
    nvmlDevice_t device;
    nvmlVgpuSchedulerGetState_t *pSchedulerState;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuSchedulerCapabilities_params
{
    nvmlDevice_t device;
    nvmlVgpuSchedulerCapabilities_t *pCapabilities;
    nvmlReturn_t _result;
};

struct nvmlDeviceSetVgpuSchedulerState_params
{
    nvmlDevice_t device;
    nvmlVgpuSchedulerSetState_t *pSchedulerState;
    nvmlReturn_t _result;
};

struct nvmlGetVgpuVersion_params
{
    nvmlVgpuVersion_t *supported;
    nvmlVgpuVersion_t *current;
    nvmlReturn_t _result;
};

struct nvmlSetVgpuVersion_params
{
    nvmlVgpuVersion_t *vgpuVersion;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuUtilization_params
{
    nvmlDevice_t device;
    unsigned long long lastSeenTimeStamp;
    nvmlValueType_t *sampleValType;
    unsigned int *vgpuInstanceSamplesCount;
    nvmlVgpuInstanceUtilizationSample_t *utilizationSamples;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuInstancesUtilizationInfo_params
{
    nvmlDevice_t device;
    nvmlVgpuInstancesUtilizationInfo_t *vgpuUtilInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuProcessUtilization_params
{
    nvmlDevice_t device;
    unsigned long long lastSeenTimeStamp;
    unsigned int *vgpuProcessSamplesCount;
    nvmlVgpuProcessUtilizationSample_t *utilizationSamples;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetVgpuProcessesUtilizationInfo_params
{
    nvmlDevice_t device;
    nvmlVgpuProcessesUtilizationInfo_t *vgpuProcUtilInfo;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetAccountingMode_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlEnableState_t *mode;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetAccountingPids_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int *count;
    unsigned int *pids;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetAccountingStats_params
{
    nvmlVgpuInstance_t vgpuInstance;
    unsigned int pid;
    nvmlAccountingStats_t *stats;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceClearAccountingPids_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetLicenseInfo_v2_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlVgpuLicenseInfo_t *licenseInfo;
    nvmlReturn_t _result;
};

struct nvmlGetExcludedDeviceCount_params
{
    unsigned int *deviceCount;
    nvmlReturn_t _result;
};

struct nvmlGetExcludedDeviceInfoByIndex_params
{
    unsigned int index;
    nvmlExcludedDeviceInfo_t *info;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMigMode_params
{
    nvmlDevice_t device;
    unsigned int *currentMode;
    unsigned int *pendingMode;
    nvmlReturn_t _result;
};

struct nvmlGpmMetricsGet_params
{
    nvmlGpmMetricsGet_t *metricsGet;
    nvmlReturn_t _result;
};

struct nvmlGpmSampleFree_params
{
    nvmlGpmSample_t gpmSample;
    nvmlReturn_t _result;
};

struct nvmlGpmSampleAlloc_params
{
    nvmlGpmSample_t *gpmSample;
    nvmlReturn_t _result;
};

struct nvmlGpmSampleGet_params
{
    nvmlDevice_t device;
    nvmlGpmSample_t gpmSample;
    nvmlReturn_t _result;
};

struct nvmlGpmMigSampleGet_params
{
    nvmlDevice_t device;
    unsigned int gpuInstanceId;
    nvmlGpmSample_t gpmSample;
    nvmlReturn_t _result;
};

struct nvmlGpmQueryDeviceSupport_params
{
    nvmlDevice_t device;
    nvmlGpmSupport_t *gpmSupport;
    nvmlReturn_t _result;
};

struct nvmlGpmQueryIfStreamingEnabled_params
{
    nvmlDevice_t device;
    unsigned int *state;
    nvmlReturn_t _result;
};

struct nvmlGpmSetStreamingEnabled_params
{
    nvmlDevice_t device;
    unsigned int state;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCapabilities_params
{
    nvmlDevice_t device;
    nvmlDeviceCapabilities_t *caps;
    nvmlReturn_t _result;
};

struct nvmlDeviceWorkloadPowerProfileGetProfilesInfo_params
{
    nvmlDevice_t device;
    nvmlWorkloadPowerProfileProfilesInfo_t *profilesInfo;
    nvmlReturn_t _result;
};

struct nvmlDeviceWorkloadPowerProfileGetCurrentProfiles_params
{
    nvmlDevice_t device;
    nvmlWorkloadPowerProfileCurrentProfiles_t *currentProfiles;
    nvmlReturn_t _result;
};

struct nvmlDeviceWorkloadPowerProfileSetRequestedProfiles_params
{
    nvmlDevice_t device;
    nvmlWorkloadPowerProfileRequestedProfiles_t *requestedProfiles;
    nvmlReturn_t _result;
};

struct nvmlDeviceWorkloadPowerProfileClearRequestedProfiles_params
{
    nvmlDevice_t device;
    nvmlWorkloadPowerProfileRequestedProfiles_t *requestedProfiles;
    nvmlReturn_t _result;
};

struct nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1_params
{
    nvmlDevice_t device;
    nvmlWorkloadPowerProfileUpdateProfiles_v1_t *updateProfiles;
    nvmlReturn_t _result;
};

struct nvmlDevicePowerSmoothingActivatePresetProfile_params
{
    nvmlDevice_t device;
    nvmlPowerSmoothingProfile_t *profile;
    nvmlReturn_t _result;
};

struct nvmlDevicePowerSmoothingUpdatePresetProfileParam_params
{
    nvmlDevice_t device;
    nvmlPowerSmoothingProfile_t *profile;
    nvmlReturn_t _result;
};

struct nvmlDevicePowerSmoothingSetState_params
{
    nvmlDevice_t device;
    nvmlPowerSmoothingState_t *state;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts_params
{
    nvmlDevice_t device;
    nvmlEccSramUniqueUncorrectedErrorCounts_t *errorCounts;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetCount_params
{
    unsigned int *deviceCount;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetHandleByIndex_params
{
    unsigned int index;
    nvmlDevice_t *device;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetHandleByPciBusId_params
{
    const char *pciBusId;
    nvmlDevice_t *device;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPciInfo_params
{
    nvmlDevice_t device;
    nvmlPciInfo_t *pci;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetPciInfo_v2_params
{
    nvmlDevice_t device;
    nvmlPciInfo_t *pci;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetNvLinkRemotePciInfo_params
{
    nvmlDevice_t device;
    unsigned int link;
    nvmlPciInfo_t *pci;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGridLicensableFeatures_params
{
    nvmlDevice_t device;
    nvmlGridLicensableFeatures_t *pGridLicensableFeatures;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGridLicensableFeatures_v2_params
{
    nvmlDevice_t device;
    nvmlGridLicensableFeatures_t *pGridLicensableFeatures;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGridLicensableFeatures_v3_params
{
    nvmlDevice_t device;
    nvmlGridLicensableFeatures_t *pGridLicensableFeatures;
    nvmlReturn_t _result;
};

struct nvmlEventSetWait_params
{
    nvmlEventSet_t set;
    nvmlEventData_t * data;
    unsigned int timeoutms;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetComputeRunningProcesses_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_v1_t *infos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetComputeRunningProcesses_v2_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_v2_t *infos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGraphicsRunningProcesses_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_v1_t *infos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetGraphicsRunningProcesses_v2_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_v2_t *infos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMPSComputeRunningProcesses_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_v1_t *infos;
    nvmlReturn_t _result;
};

struct nvmlDeviceGetMPSComputeRunningProcesses_v2_params
{
    nvmlDevice_t device;
    unsigned int *infoCount;
    nvmlProcessInfo_v2_t *infos;
    nvmlReturn_t _result;
};

struct nvmlVgpuInstanceGetLicenseInfo_params
{
    nvmlVgpuInstance_t vgpuInstance;
    nvmlVgpuLicenseInfo_t *licenseInfo;
    nvmlReturn_t _result;
};

enum nvml_funcs
{
    unix_attach,
    unix_detach,
    unix_nvmlErrorString,
    unix_nvmlInit_v2,
    unix_nvmlInitWithFlags,
    unix_nvmlShutdown,
    unix_nvmlSystemGetDriverVersion,
    unix_nvmlSystemGetNVMLVersion,
    unix_nvmlSystemGetCudaDriverVersion,
    unix_nvmlSystemGetCudaDriverVersion_v2,
    unix_nvmlSystemGetProcessName,
    unix_nvmlSystemGetHicVersion,
    unix_nvmlSystemGetDriverBranch,
    unix_nvmlUnitGetCount,
    unix_nvmlUnitGetHandleByIndex,
    unix_nvmlUnitGetUnitInfo,
    unix_nvmlUnitGetLedState,
    unix_nvmlUnitGetPsuInfo,
    unix_nvmlUnitGetTemperature,
    unix_nvmlUnitGetFanSpeedInfo,
    unix_nvmlUnitGetDevices,
    unix_nvmlDeviceGetCount_v2,
    unix_nvmlDeviceGetHandleByIndex_v2,
    unix_nvmlDeviceGetHandleBySerial,
    unix_nvmlDeviceGetHandleByUUID,
    unix_nvmlDeviceGetHandleByUUIDV,
    unix_nvmlDeviceGetHandleByPciBusId_v2,
    unix_nvmlDeviceGetName,
    unix_nvmlDeviceGetBrand,
    unix_nvmlDeviceGetIndex,
    unix_nvmlDeviceGetSerial,
    unix_nvmlDeviceGetModuleId,
    unix_nvmlDeviceGetC2cModeInfoV,
    unix_nvmlDeviceGetNumaNodeId,
    unix_nvmlDeviceGetRepairStatus,
    unix_nvmlDeviceGetUnrepairableMemoryFlag_v1,
    unix_nvmlDeviceGetP2PStatus,
    unix_nvmlDeviceGetUUID,
    unix_nvmlDeviceGetBoardPartNumber,
    unix_nvmlDeviceGetInforomVersion,
    unix_nvmlDeviceGetInforomImageVersion,
    unix_nvmlDeviceGetInforomConfigurationChecksum,
    unix_nvmlDeviceValidateInforom,
    unix_nvmlDeviceGetLastBBXFlushTime,
    unix_nvmlDeviceGetDisplayMode,
    unix_nvmlDeviceGetDisplayActive,
    unix_nvmlDeviceGetPciInfoExt,
    unix_nvmlDeviceGetPciInfo_v3,
    unix_nvmlDeviceGetMaxPcieLinkGeneration,
    unix_nvmlDeviceGetGpuMaxPcieLinkGeneration,
    unix_nvmlDeviceGetMaxPcieLinkWidth,
    unix_nvmlDeviceGetCurrPcieLinkGeneration,
    unix_nvmlDeviceGetCurrPcieLinkWidth,
    unix_nvmlDeviceGetPcieThroughput,
    unix_nvmlDeviceGetPcieReplayCounter,
    unix_nvmlDeviceGetClockInfo,
    unix_nvmlDeviceGetMaxClockInfo,
    unix_nvmlDeviceGetGpcClkVfOffset,
    unix_nvmlDeviceGetApplicationsClock,
    unix_nvmlDeviceGetDefaultApplicationsClock,
    unix_nvmlDeviceGetClock,
    unix_nvmlDeviceGetMaxCustomerBoostClock,
    unix_nvmlDeviceGetSupportedMemoryClocks,
    unix_nvmlDeviceGetSupportedGraphicsClocks,
    unix_nvmlDeviceGetAutoBoostedClocksEnabled,
    unix_nvmlDeviceGetFanSpeed,
    unix_nvmlDeviceGetFanSpeed_v2,
    unix_nvmlDeviceGetFanSpeedRPM,
    unix_nvmlDeviceGetTargetFanSpeed,
    unix_nvmlDeviceGetMinMaxFanSpeed,
    unix_nvmlDeviceGetFanControlPolicy_v2,
    unix_nvmlDeviceGetNumFans,
    unix_nvmlDeviceGetTemperature,
    unix_nvmlDeviceGetCoolerInfo,
    unix_nvmlDeviceGetTemperatureV,
    unix_nvmlDeviceGetTemperatureThreshold,
    unix_nvmlDeviceGetMarginTemperature,
    unix_nvmlDeviceGetThermalSettings,
    unix_nvmlDeviceGetPerformanceState,
    unix_nvmlDeviceGetCurrentClocksEventReasons,
    unix_nvmlDeviceGetCurrentClocksThrottleReasons,
    unix_nvmlDeviceGetSupportedClocksEventReasons,
    unix_nvmlDeviceGetSupportedClocksThrottleReasons,
    unix_nvmlDeviceGetPowerState,
    unix_nvmlDeviceGetDynamicPstatesInfo,
    unix_nvmlDeviceGetMemClkVfOffset,
    unix_nvmlDeviceGetMinMaxClockOfPState,
    unix_nvmlDeviceGetSupportedPerformanceStates,
    unix_nvmlDeviceGetGpcClkMinMaxVfOffset,
    unix_nvmlDeviceGetMemClkMinMaxVfOffset,
    unix_nvmlDeviceGetClockOffsets,
    unix_nvmlDeviceSetClockOffsets,
    unix_nvmlDeviceGetPerformanceModes,
    unix_nvmlDeviceGetCurrentClockFreqs,
    unix_nvmlDeviceGetPowerManagementMode,
    unix_nvmlDeviceGetPowerManagementLimit,
    unix_nvmlDeviceGetPowerManagementLimitConstraints,
    unix_nvmlDeviceGetPowerManagementDefaultLimit,
    unix_nvmlDeviceGetPowerUsage,
    unix_nvmlDeviceGetPowerMizerMode_v1,
    unix_nvmlDeviceSetPowerMizerMode_v1,
    unix_nvmlDeviceGetTotalEnergyConsumption,
    unix_nvmlDeviceGetEnforcedPowerLimit,
    unix_nvmlDeviceGetGpuOperationMode,
    unix_nvmlDeviceGetMemoryInfo,
    unix_nvmlDeviceGetMemoryInfo_v2,
    unix_nvmlDeviceGetComputeMode,
    unix_nvmlDeviceGetCudaComputeCapability,
    unix_nvmlDeviceGetDramEncryptionMode,
    unix_nvmlDeviceSetDramEncryptionMode,
    unix_nvmlDeviceGetEccMode,
    unix_nvmlDeviceGetDefaultEccMode,
    unix_nvmlDeviceGetBoardId,
    unix_nvmlDeviceGetMultiGpuBoard,
    unix_nvmlDeviceGetTotalEccErrors,
    unix_nvmlDeviceGetDetailedEccErrors,
    unix_nvmlDeviceGetMemoryErrorCounter,
    unix_nvmlDeviceGetUtilizationRates,
    unix_nvmlDeviceGetEncoderUtilization,
    unix_nvmlDeviceGetEncoderCapacity,
    unix_nvmlDeviceGetEncoderStats,
    unix_nvmlDeviceGetEncoderSessions,
    unix_nvmlDeviceGetDecoderUtilization,
    unix_nvmlDeviceGetJpgUtilization,
    unix_nvmlDeviceGetOfaUtilization,
    unix_nvmlDeviceGetFBCStats,
    unix_nvmlDeviceGetFBCSessions,
    unix_nvmlDeviceGetVbiosVersion,
    unix_nvmlDeviceGetBridgeChipInfo,
    unix_nvmlDeviceGetComputeRunningProcesses_v3,
    unix_nvmlDeviceGetGraphicsRunningProcesses_v3,
    unix_nvmlDeviceGetMPSComputeRunningProcesses_v3,
    unix_nvmlDeviceGetRunningProcessDetailList,
    unix_nvmlDeviceOnSameBoard,
    unix_nvmlDeviceGetAPIRestriction,
    unix_nvmlDeviceGetSamples,
    unix_nvmlDeviceGetBAR1MemoryInfo,
    unix_nvmlDeviceGetViolationStatus,
    unix_nvmlDeviceGetIrqNum,
    unix_nvmlDeviceGetNumGpuCores,
    unix_nvmlDeviceGetPowerSource,
    unix_nvmlDeviceGetMemoryBusWidth,
    unix_nvmlDeviceGetPcieLinkMaxSpeed,
    unix_nvmlDeviceGetPcieSpeed,
    unix_nvmlDeviceGetAdaptiveClockInfoStatus,
    unix_nvmlDeviceGetBusType,
    unix_nvmlDeviceGetGpuFabricInfo,
    unix_nvmlDeviceGetGpuFabricInfoV,
    unix_nvmlSystemGetConfComputeCapabilities,
    unix_nvmlSystemGetConfComputeState,
    unix_nvmlDeviceGetConfComputeMemSizeInfo,
    unix_nvmlSystemGetConfComputeGpusReadyState,
    unix_nvmlDeviceGetConfComputeProtectedMemoryUsage,
    unix_nvmlDeviceGetConfComputeGpuCertificate,
    unix_nvmlDeviceGetConfComputeGpuAttestationReport,
    unix_nvmlSystemGetConfComputeKeyRotationThresholdInfo,
    unix_nvmlDeviceSetConfComputeUnprotectedMemSize,
    unix_nvmlSystemSetConfComputeGpusReadyState,
    unix_nvmlSystemSetConfComputeKeyRotationThresholdInfo,
    unix_nvmlSystemGetConfComputeSettings,
    unix_nvmlDeviceGetGspFirmwareVersion,
    unix_nvmlDeviceGetGspFirmwareMode,
    unix_nvmlDeviceGetSramEccErrorStatus,
    unix_nvmlDeviceSetPowerManagementLimit_v2,
    unix_nvmlDeviceGetAccountingMode,
    unix_nvmlDeviceGetAccountingStats,
    unix_nvmlDeviceGetAccountingPids,
    unix_nvmlDeviceGetAccountingBufferSize,
    unix_nvmlDeviceGetRetiredPages,
    unix_nvmlDeviceGetRetiredPages_v2,
    unix_nvmlDeviceGetRetiredPagesPendingStatus,
    unix_nvmlDeviceGetRemappedRows,
    unix_nvmlDeviceGetRowRemapperHistogram,
    unix_nvmlDeviceGetArchitecture,
    unix_nvmlDeviceGetProcessUtilization,
    unix_nvmlDeviceGetProcessesUtilizationInfo,
    unix_nvmlDeviceGetPlatformInfo,
    unix_nvmlDeviceGetPdi,
    unix_nvmlDeviceResetApplicationsClocks,
    unix_nvmlDeviceSetAutoBoostedClocksEnabled,
    unix_nvmlDeviceSetDefaultFanSpeed_v2,
    unix_nvmlDeviceSetFanControlPolicy,
    unix_nvmlDeviceSetTemperatureThreshold,
    unix_nvmlDeviceSetFanSpeed_v2,
    unix_nvmlDeviceSetGpcClkVfOffset,
    unix_nvmlDeviceSetMemClkVfOffset,
    unix_nvmlDeviceGetNvLinkState,
    unix_nvmlDeviceGetNvLinkVersion,
    unix_nvmlDeviceGetNvLinkCapability,
    unix_nvmlDeviceGetNvLinkRemotePciInfo_v2,
    unix_nvmlDeviceGetNvLinkErrorCounter,
    unix_nvmlDeviceResetNvLinkErrorCounters,
    unix_nvmlDeviceSetNvLinkUtilizationControl,
    unix_nvmlDeviceGetNvLinkUtilizationControl,
    unix_nvmlDeviceGetNvLinkUtilizationCounter,
    unix_nvmlDeviceFreezeNvLinkUtilizationCounter,
    unix_nvmlDeviceResetNvLinkUtilizationCounter,
    unix_nvmlDeviceGetNvLinkRemoteDeviceType,
    unix_nvmlDeviceSetNvLinkDeviceLowPowerThreshold,
    unix_nvmlSystemSetNvlinkBwMode,
    unix_nvmlSystemGetNvlinkBwMode,
    unix_nvmlDeviceGetNvlinkSupportedBwModes,
    unix_nvmlDeviceGetNvlinkBwMode,
    unix_nvmlDeviceSetNvlinkBwMode,
    unix_nvmlDeviceGetNvLinkInfo,
    unix_nvmlEventSetCreate,
    unix_nvmlEventSetWait_v2,
    unix_nvmlEventSetFree,
    unix_nvmlSystemEventSetCreate,
    unix_nvmlSystemEventSetFree,
    unix_nvmlSystemRegisterEvents,
    unix_nvmlSystemEventSetWait,
    unix_nvmlDeviceGetFieldValues,
    unix_nvmlDeviceClearFieldValues,
    unix_nvmlDeviceGetVirtualizationMode,
    unix_nvmlDeviceGetHostVgpuMode,
    unix_nvmlDeviceSetVirtualizationMode,
    unix_nvmlDeviceGetVgpuHeterogeneousMode,
    unix_nvmlDeviceSetVgpuHeterogeneousMode,
    unix_nvmlVgpuInstanceGetPlacementId,
    unix_nvmlDeviceGetVgpuTypeSupportedPlacements,
    unix_nvmlDeviceGetVgpuTypeCreatablePlacements,
    unix_nvmlVgpuTypeGetGspHeapSize,
    unix_nvmlVgpuTypeGetFbReservation,
    unix_nvmlVgpuInstanceGetRuntimeStateSize,
    unix_nvmlDeviceSetVgpuCapabilities,
    unix_nvmlDeviceGetGridLicensableFeatures_v4,
    unix_nvmlGetVgpuDriverCapabilities,
    unix_nvmlDeviceGetVgpuCapabilities,
    unix_nvmlDeviceGetSupportedVgpus,
    unix_nvmlDeviceGetCreatableVgpus,
    unix_nvmlVgpuTypeGetClass,
    unix_nvmlVgpuTypeGetName,
    unix_nvmlVgpuTypeGetGpuInstanceProfileId,
    unix_nvmlVgpuTypeGetDeviceID,
    unix_nvmlVgpuTypeGetFramebufferSize,
    unix_nvmlVgpuTypeGetNumDisplayHeads,
    unix_nvmlVgpuTypeGetResolution,
    unix_nvmlVgpuTypeGetLicense,
    unix_nvmlVgpuTypeGetFrameRateLimit,
    unix_nvmlVgpuTypeGetMaxInstances,
    unix_nvmlVgpuTypeGetMaxInstancesPerVm,
    unix_nvmlVgpuTypeGetBAR1Info,
    unix_nvmlDeviceGetActiveVgpus,
    unix_nvmlVgpuInstanceGetVmID,
    unix_nvmlVgpuInstanceGetUUID,
    unix_nvmlVgpuInstanceGetVmDriverVersion,
    unix_nvmlVgpuInstanceGetFbUsage,
    unix_nvmlVgpuInstanceGetLicenseStatus,
    unix_nvmlVgpuInstanceGetType,
    unix_nvmlVgpuInstanceGetFrameRateLimit,
    unix_nvmlVgpuInstanceGetEccMode,
    unix_nvmlVgpuInstanceGetEncoderCapacity,
    unix_nvmlVgpuInstanceSetEncoderCapacity,
    unix_nvmlVgpuInstanceGetEncoderStats,
    unix_nvmlVgpuInstanceGetEncoderSessions,
    unix_nvmlVgpuInstanceGetFBCStats,
    unix_nvmlVgpuInstanceGetFBCSessions,
    unix_nvmlVgpuInstanceGetGpuInstanceId,
    unix_nvmlVgpuInstanceGetGpuPciId,
    unix_nvmlVgpuTypeGetCapabilities,
    unix_nvmlVgpuInstanceGetMdevUUID,
    unix_nvmlGpuInstanceGetCreatableVgpus,
    unix_nvmlVgpuTypeGetMaxInstancesPerGpuInstance,
    unix_nvmlGpuInstanceGetActiveVgpus,
    unix_nvmlGpuInstanceSetVgpuSchedulerState,
    unix_nvmlGpuInstanceGetVgpuSchedulerState,
    unix_nvmlGpuInstanceGetVgpuSchedulerLog,
    unix_nvmlGpuInstanceGetVgpuTypeCreatablePlacements,
    unix_nvmlGpuInstanceGetVgpuHeterogeneousMode,
    unix_nvmlGpuInstanceSetVgpuHeterogeneousMode,
    unix_nvmlVgpuInstanceGetMetadata,
    unix_nvmlDeviceGetVgpuMetadata,
    unix_nvmlGetVgpuCompatibility,
    unix_nvmlDeviceGetPgpuMetadataString,
    unix_nvmlDeviceGetVgpuSchedulerLog,
    unix_nvmlDeviceGetVgpuSchedulerState,
    unix_nvmlDeviceGetVgpuSchedulerCapabilities,
    unix_nvmlDeviceSetVgpuSchedulerState,
    unix_nvmlGetVgpuVersion,
    unix_nvmlSetVgpuVersion,
    unix_nvmlDeviceGetVgpuUtilization,
    unix_nvmlDeviceGetVgpuInstancesUtilizationInfo,
    unix_nvmlDeviceGetVgpuProcessUtilization,
    unix_nvmlDeviceGetVgpuProcessesUtilizationInfo,
    unix_nvmlVgpuInstanceGetAccountingMode,
    unix_nvmlVgpuInstanceGetAccountingPids,
    unix_nvmlVgpuInstanceGetAccountingStats,
    unix_nvmlVgpuInstanceClearAccountingPids,
    unix_nvmlVgpuInstanceGetLicenseInfo_v2,
    unix_nvmlGetExcludedDeviceCount,
    unix_nvmlGetExcludedDeviceInfoByIndex,
    unix_nvmlDeviceGetMigMode,
    unix_nvmlGpmMetricsGet,
    unix_nvmlGpmSampleFree,
    unix_nvmlGpmSampleAlloc,
    unix_nvmlGpmSampleGet,
    unix_nvmlGpmMigSampleGet,
    unix_nvmlGpmQueryDeviceSupport,
    unix_nvmlGpmQueryIfStreamingEnabled,
    unix_nvmlGpmSetStreamingEnabled,
    unix_nvmlDeviceGetCapabilities,
    unix_nvmlDeviceWorkloadPowerProfileGetProfilesInfo,
    unix_nvmlDeviceWorkloadPowerProfileGetCurrentProfiles,
    unix_nvmlDeviceWorkloadPowerProfileSetRequestedProfiles,
    unix_nvmlDeviceWorkloadPowerProfileClearRequestedProfiles,
    unix_nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1,
    unix_nvmlDevicePowerSmoothingActivatePresetProfile,
    unix_nvmlDevicePowerSmoothingUpdatePresetProfileParam,
    unix_nvmlDevicePowerSmoothingSetState,
    unix_nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts,
    unix_nvmlInit,
    unix_nvmlDeviceGetCount,
    unix_nvmlDeviceGetHandleByIndex,
    unix_nvmlDeviceGetHandleByPciBusId,
    unix_nvmlDeviceGetPciInfo,
    unix_nvmlDeviceGetPciInfo_v2,
    unix_nvmlDeviceGetNvLinkRemotePciInfo,
    unix_nvmlDeviceGetGridLicensableFeatures,
    unix_nvmlDeviceGetGridLicensableFeatures_v2,
    unix_nvmlDeviceGetGridLicensableFeatures_v3,
    unix_nvmlEventSetWait,
    unix_nvmlDeviceGetComputeRunningProcesses,
    unix_nvmlDeviceGetComputeRunningProcesses_v2,
    unix_nvmlDeviceGetGraphicsRunningProcesses,
    unix_nvmlDeviceGetGraphicsRunningProcesses_v2,
    unix_nvmlDeviceGetMPSComputeRunningProcesses,
    unix_nvmlDeviceGetMPSComputeRunningProcesses_v2,
    unix_nvmlVgpuInstanceGetLicenseInfo,
};
