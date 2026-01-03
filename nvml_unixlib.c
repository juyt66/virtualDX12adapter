#if 0
#pragma makedep unix
#endif

#define WINE_UNIX_LIB

#include <stdarg.h>
#include <dlfcn.h>

#include "winternl.h"
#include "winbase.h"
#include "ntstatus.h"
#include "wine/unixlib.h"

#define NVML_STATIC_IMPORT

#include "./nvml_private.h"

static void *libnvidia_ml_handle = NULL;

static const char* (*pnvmlErrorString)(nvmlReturn_t result) = NULL;

static NTSTATUS wine_nvmlErrorString(void *args)
{
    struct nvmlErrorString_params *params = args;
    params->errorString = pnvmlErrorString ? pnvmlErrorString(params->result) : "Unknown Error";
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlInit_v2)(void) = NULL;

static NTSTATUS wine_nvmlInit_v2(void *args)
{
    nvmlReturn_t *result = args;
    *result = (pnvmlInit_v2
        ? pnvmlInit_v2()
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlInitWithFlags)(unsigned int flags) = NULL;

static NTSTATUS wine_nvmlInitWithFlags(void *args)
{
    struct nvmlInitWithFlags_params *params = args;
    params->_result = (pnvmlInitWithFlags
        ? pnvmlInitWithFlags(params->flags)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlShutdown)(void) = NULL;

static NTSTATUS wine_nvmlShutdown(void *args)
{
    nvmlReturn_t *result = args;
    *result = (pnvmlShutdown
        ? pnvmlShutdown()
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetDriverVersion)(char *version, unsigned int length) = NULL;

static NTSTATUS wine_nvmlSystemGetDriverVersion(void *args)
{
    struct nvmlSystemGetDriverVersion_params *params = args;
    params->_result = (pnvmlSystemGetDriverVersion
        ? pnvmlSystemGetDriverVersion(params->version, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetNVMLVersion)(char *version, unsigned int length) = NULL;

static NTSTATUS wine_nvmlSystemGetNVMLVersion(void *args)
{
    struct nvmlSystemGetNVMLVersion_params *params = args;
    params->_result = (pnvmlSystemGetNVMLVersion
        ? pnvmlSystemGetNVMLVersion(params->version, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetCudaDriverVersion)(int *cudaDriverVersion) = NULL;

static NTSTATUS wine_nvmlSystemGetCudaDriverVersion(void *args)
{
    struct nvmlSystemGetCudaDriverVersion_params *params = args;
    params->_result = (pnvmlSystemGetCudaDriverVersion
        ? pnvmlSystemGetCudaDriverVersion(params->cudaDriverVersion)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetCudaDriverVersion_v2)(int *cudaDriverVersion) = NULL;

static NTSTATUS wine_nvmlSystemGetCudaDriverVersion_v2(void *args)
{
    struct nvmlSystemGetCudaDriverVersion_v2_params *params = args;
    params->_result = (pnvmlSystemGetCudaDriverVersion_v2
        ? pnvmlSystemGetCudaDriverVersion_v2(params->cudaDriverVersion)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetProcessName)(unsigned int pid, char *name, unsigned int length) = NULL;

static NTSTATUS wine_nvmlSystemGetProcessName(void *args)
{
    struct nvmlSystemGetProcessName_params *params = args;
    params->_result = (pnvmlSystemGetProcessName
        ? pnvmlSystemGetProcessName(params->pid, params->name, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetHicVersion)(unsigned int *hwbcCount, nvmlHwbcEntry_t *hwbcEntries) = NULL;

static NTSTATUS wine_nvmlSystemGetHicVersion(void *args)
{
    struct nvmlSystemGetHicVersion_params *params = args;
    params->_result = (pnvmlSystemGetHicVersion
        ? pnvmlSystemGetHicVersion(params->hwbcCount, params->hwbcEntries)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetDriverBranch)(nvmlSystemDriverBranchInfo_t *branchInfo, unsigned int length) = NULL;

static NTSTATUS wine_nvmlSystemGetDriverBranch(void *args)
{
    struct nvmlSystemGetDriverBranch_params *params = args;
    params->_result = (pnvmlSystemGetDriverBranch
        ? pnvmlSystemGetDriverBranch(params->branchInfo, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlUnitGetCount)(unsigned int *unitCount) = NULL;

static NTSTATUS wine_nvmlUnitGetCount(void *args)
{
    struct nvmlUnitGetCount_params *params = args;
    params->_result = (pnvmlUnitGetCount
        ? pnvmlUnitGetCount(params->unitCount)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlUnitGetHandleByIndex)(unsigned int index, nvmlUnit_t *unit) = NULL;

static NTSTATUS wine_nvmlUnitGetHandleByIndex(void *args)
{
    struct nvmlUnitGetHandleByIndex_params *params = args;
    params->_result = (pnvmlUnitGetHandleByIndex
        ? pnvmlUnitGetHandleByIndex(params->index, params->unit)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlUnitGetUnitInfo)(nvmlUnit_t unit, nvmlUnitInfo_t *info) = NULL;

static NTSTATUS wine_nvmlUnitGetUnitInfo(void *args)
{
    struct nvmlUnitGetUnitInfo_params *params = args;
    params->_result = (pnvmlUnitGetUnitInfo
        ? pnvmlUnitGetUnitInfo(params->unit, params->info)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlUnitGetLedState)(nvmlUnit_t unit, nvmlLedState_t *state) = NULL;

static NTSTATUS wine_nvmlUnitGetLedState(void *args)
{
    struct nvmlUnitGetLedState_params *params = args;
    params->_result = (pnvmlUnitGetLedState
        ? pnvmlUnitGetLedState(params->unit, params->state)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlUnitGetPsuInfo)(nvmlUnit_t unit, nvmlPSUInfo_t *psu) = NULL;

static NTSTATUS wine_nvmlUnitGetPsuInfo(void *args)
{
    struct nvmlUnitGetPsuInfo_params *params = args;
    params->_result = (pnvmlUnitGetPsuInfo
        ? pnvmlUnitGetPsuInfo(params->unit, params->psu)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlUnitGetTemperature)(nvmlUnit_t unit, unsigned int type, unsigned int *temp) = NULL;

static NTSTATUS wine_nvmlUnitGetTemperature(void *args)
{
    struct nvmlUnitGetTemperature_params *params = args;
    params->_result = (pnvmlUnitGetTemperature
        ? pnvmlUnitGetTemperature(params->unit, params->type, params->temp)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlUnitGetFanSpeedInfo)(nvmlUnit_t unit, nvmlUnitFanSpeeds_t *fanSpeeds) = NULL;

static NTSTATUS wine_nvmlUnitGetFanSpeedInfo(void *args)
{
    struct nvmlUnitGetFanSpeedInfo_params *params = args;
    params->_result = (pnvmlUnitGetFanSpeedInfo
        ? pnvmlUnitGetFanSpeedInfo(params->unit, params->fanSpeeds)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlUnitGetDevices)(nvmlUnit_t unit, unsigned int *deviceCount, nvmlDevice_t *devices) = NULL;

static NTSTATUS wine_nvmlUnitGetDevices(void *args)
{
    struct nvmlUnitGetDevices_params *params = args;
    params->_result = (pnvmlUnitGetDevices
        ? pnvmlUnitGetDevices(params->unit, params->deviceCount, params->devices)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCount_v2)(unsigned int *deviceCount) = NULL;

static NTSTATUS wine_nvmlDeviceGetCount_v2(void *args)
{
    struct nvmlDeviceGetCount_v2_params *params = args;
    params->_result = (pnvmlDeviceGetCount_v2
        ? pnvmlDeviceGetCount_v2(params->deviceCount)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetHandleByIndex_v2)(unsigned int index, nvmlDevice_t *device) = NULL;

static NTSTATUS wine_nvmlDeviceGetHandleByIndex_v2(void *args)
{
    struct nvmlDeviceGetHandleByIndex_v2_params *params = args;
    params->_result = (pnvmlDeviceGetHandleByIndex_v2
        ? pnvmlDeviceGetHandleByIndex_v2(params->index, params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetHandleBySerial)(const char *serial, nvmlDevice_t *device) = NULL;

static NTSTATUS wine_nvmlDeviceGetHandleBySerial(void *args)
{
    struct nvmlDeviceGetHandleBySerial_params *params = args;
    params->_result = (pnvmlDeviceGetHandleBySerial
        ? pnvmlDeviceGetHandleBySerial(params->serial, params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetHandleByUUID)(const char *uuid, nvmlDevice_t *device) = NULL;

static NTSTATUS wine_nvmlDeviceGetHandleByUUID(void *args)
{
    struct nvmlDeviceGetHandleByUUID_params *params = args;
    params->_result = (pnvmlDeviceGetHandleByUUID
        ? pnvmlDeviceGetHandleByUUID(params->uuid, params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetHandleByUUIDV)(const nvmlUUID_t *uuid, nvmlDevice_t *device) = NULL;

static NTSTATUS wine_nvmlDeviceGetHandleByUUIDV(void *args)
{
    struct nvmlDeviceGetHandleByUUIDV_params *params = args;
    params->_result = (pnvmlDeviceGetHandleByUUIDV
        ? pnvmlDeviceGetHandleByUUIDV(params->uuid, params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetHandleByPciBusId_v2)(const char *pciBusId, nvmlDevice_t *device) = NULL;

static NTSTATUS wine_nvmlDeviceGetHandleByPciBusId_v2(void *args)
{
    struct nvmlDeviceGetHandleByPciBusId_v2_params *params = args;
    params->_result = (pnvmlDeviceGetHandleByPciBusId_v2
        ? pnvmlDeviceGetHandleByPciBusId_v2(params->pciBusId, params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetName)(nvmlDevice_t device, char *name, unsigned int length) = NULL;

static NTSTATUS wine_nvmlDeviceGetName(void *args)
{
    struct nvmlDeviceGetName_params *params = args;
    params->_result = (pnvmlDeviceGetName
        ? pnvmlDeviceGetName(params->device, params->name, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetBrand)(nvmlDevice_t device, nvmlBrandType_t *type) = NULL;

static NTSTATUS wine_nvmlDeviceGetBrand(void *args)
{
    struct nvmlDeviceGetBrand_params *params = args;
    params->_result = (pnvmlDeviceGetBrand
        ? pnvmlDeviceGetBrand(params->device, params->type)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetIndex)(nvmlDevice_t device, unsigned int *index) = NULL;

static NTSTATUS wine_nvmlDeviceGetIndex(void *args)
{
    struct nvmlDeviceGetIndex_params *params = args;
    params->_result = (pnvmlDeviceGetIndex
        ? pnvmlDeviceGetIndex(params->device, params->index)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSerial)(nvmlDevice_t device, char *serial, unsigned int length) = NULL;

static NTSTATUS wine_nvmlDeviceGetSerial(void *args)
{
    struct nvmlDeviceGetSerial_params *params = args;
    params->_result = (pnvmlDeviceGetSerial
        ? pnvmlDeviceGetSerial(params->device, params->serial, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetModuleId)(nvmlDevice_t device, unsigned int *moduleId) = NULL;

static NTSTATUS wine_nvmlDeviceGetModuleId(void *args)
{
    struct nvmlDeviceGetModuleId_params *params = args;
    params->_result = (pnvmlDeviceGetModuleId
        ? pnvmlDeviceGetModuleId(params->device, params->moduleId)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetC2cModeInfoV)(nvmlDevice_t device, nvmlC2cModeInfo_v1_t *c2cModeInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetC2cModeInfoV(void *args)
{
    struct nvmlDeviceGetC2cModeInfoV_params *params = args;
    params->_result = (pnvmlDeviceGetC2cModeInfoV
        ? pnvmlDeviceGetC2cModeInfoV(params->device, params->c2cModeInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNumaNodeId)(nvmlDevice_t device, unsigned int *node) = NULL;

static NTSTATUS wine_nvmlDeviceGetNumaNodeId(void *args)
{
    struct nvmlDeviceGetNumaNodeId_params *params = args;
    params->_result = (pnvmlDeviceGetNumaNodeId
        ? pnvmlDeviceGetNumaNodeId(params->device, params->node)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetRepairStatus)(nvmlDevice_t device, nvmlRepairStatus_t *repairStatus) = NULL;

static NTSTATUS wine_nvmlDeviceGetRepairStatus(void *args)
{
    struct nvmlDeviceGetRepairStatus_params *params = args;
    params->_result = (pnvmlDeviceGetRepairStatus
        ? pnvmlDeviceGetRepairStatus(params->device, params->repairStatus)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetUnrepairableMemoryFlag_v1)(nvmlDevice_t device, nvmlUnrepairableMemoryStatus_v1_t *unrepairableMemoryStatus) = NULL;

static NTSTATUS wine_nvmlDeviceGetUnrepairableMemoryFlag_v1(void *args)
{
    struct nvmlDeviceGetUnrepairableMemoryFlag_v1_params *params = args;
    params->_result = (pnvmlDeviceGetUnrepairableMemoryFlag_v1
        ? pnvmlDeviceGetUnrepairableMemoryFlag_v1(params->device, params->unrepairableMemoryStatus)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetP2PStatus)(nvmlDevice_t device1, nvmlDevice_t device2, nvmlGpuP2PCapsIndex_t p2pIndex, nvmlGpuP2PStatus_t *p2pStatus) = NULL;

static NTSTATUS wine_nvmlDeviceGetP2PStatus(void *args)
{
    struct nvmlDeviceGetP2PStatus_params *params = args;
    params->_result = (pnvmlDeviceGetP2PStatus
        ? pnvmlDeviceGetP2PStatus(params->device1, params->device2, params->p2pIndex, params->p2pStatus)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetUUID)(nvmlDevice_t device, char *uuid, unsigned int length) = NULL;

static NTSTATUS wine_nvmlDeviceGetUUID(void *args)
{
    struct nvmlDeviceGetUUID_params *params = args;
    params->_result = (pnvmlDeviceGetUUID
        ? pnvmlDeviceGetUUID(params->device, params->uuid, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetBoardPartNumber)(nvmlDevice_t device, char* partNumber, unsigned int length) = NULL;

static NTSTATUS wine_nvmlDeviceGetBoardPartNumber(void *args)
{
    struct nvmlDeviceGetBoardPartNumber_params *params = args;
    params->_result = (pnvmlDeviceGetBoardPartNumber
        ? pnvmlDeviceGetBoardPartNumber(params->device, params->partNumber, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetInforomVersion)(nvmlDevice_t device, nvmlInforomObject_t object, char *version, unsigned int length) = NULL;

static NTSTATUS wine_nvmlDeviceGetInforomVersion(void *args)
{
    struct nvmlDeviceGetInforomVersion_params *params = args;
    params->_result = (pnvmlDeviceGetInforomVersion
        ? pnvmlDeviceGetInforomVersion(params->device, params->object, params->version, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetInforomImageVersion)(nvmlDevice_t device, char *version, unsigned int length) = NULL;

static NTSTATUS wine_nvmlDeviceGetInforomImageVersion(void *args)
{
    struct nvmlDeviceGetInforomImageVersion_params *params = args;
    params->_result = (pnvmlDeviceGetInforomImageVersion
        ? pnvmlDeviceGetInforomImageVersion(params->device, params->version, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetInforomConfigurationChecksum)(nvmlDevice_t device, unsigned int *checksum) = NULL;

static NTSTATUS wine_nvmlDeviceGetInforomConfigurationChecksum(void *args)
{
    struct nvmlDeviceGetInforomConfigurationChecksum_params *params = args;
    params->_result = (pnvmlDeviceGetInforomConfigurationChecksum
        ? pnvmlDeviceGetInforomConfigurationChecksum(params->device, params->checksum)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceValidateInforom)(nvmlDevice_t device) = NULL;

static NTSTATUS wine_nvmlDeviceValidateInforom(void *args)
{
    struct nvmlDeviceValidateInforom_params *params = args;
    params->_result = (pnvmlDeviceValidateInforom
        ? pnvmlDeviceValidateInforom(params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetLastBBXFlushTime)(nvmlDevice_t device, unsigned long long *timestamp, unsigned long *durationUs) = NULL;

static NTSTATUS wine_nvmlDeviceGetLastBBXFlushTime(void *args)
{
    struct nvmlDeviceGetLastBBXFlushTime_params *params = args;
    params->_result = (pnvmlDeviceGetLastBBXFlushTime
        ? pnvmlDeviceGetLastBBXFlushTime(params->device, params->timestamp, params->durationUs)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetDisplayMode)(nvmlDevice_t device, nvmlEnableState_t *display) = NULL;

static NTSTATUS wine_nvmlDeviceGetDisplayMode(void *args)
{
    struct nvmlDeviceGetDisplayMode_params *params = args;
    params->_result = (pnvmlDeviceGetDisplayMode
        ? pnvmlDeviceGetDisplayMode(params->device, params->display)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetDisplayActive)(nvmlDevice_t device, nvmlEnableState_t *isActive) = NULL;

static NTSTATUS wine_nvmlDeviceGetDisplayActive(void *args)
{
    struct nvmlDeviceGetDisplayActive_params *params = args;
    params->_result = (pnvmlDeviceGetDisplayActive
        ? pnvmlDeviceGetDisplayActive(params->device, params->isActive)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPciInfoExt)(nvmlDevice_t device, nvmlPciInfoExt_t *pci) = NULL;

static NTSTATUS wine_nvmlDeviceGetPciInfoExt(void *args)
{
    struct nvmlDeviceGetPciInfoExt_params *params = args;
    params->_result = (pnvmlDeviceGetPciInfoExt
        ? pnvmlDeviceGetPciInfoExt(params->device, params->pci)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPciInfo_v3)(nvmlDevice_t device, nvmlPciInfo_t *pci) = NULL;

static NTSTATUS wine_nvmlDeviceGetPciInfo_v3(void *args)
{
    struct nvmlDeviceGetPciInfo_v3_params *params = args;
    params->_result = (pnvmlDeviceGetPciInfo_v3
        ? pnvmlDeviceGetPciInfo_v3(params->device, params->pci)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMaxPcieLinkGeneration)(nvmlDevice_t device, unsigned int *maxLinkGen) = NULL;

static NTSTATUS wine_nvmlDeviceGetMaxPcieLinkGeneration(void *args)
{
    struct nvmlDeviceGetMaxPcieLinkGeneration_params *params = args;
    params->_result = (pnvmlDeviceGetMaxPcieLinkGeneration
        ? pnvmlDeviceGetMaxPcieLinkGeneration(params->device, params->maxLinkGen)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGpuMaxPcieLinkGeneration)(nvmlDevice_t device, unsigned int *maxLinkGenDevice) = NULL;

static NTSTATUS wine_nvmlDeviceGetGpuMaxPcieLinkGeneration(void *args)
{
    struct nvmlDeviceGetGpuMaxPcieLinkGeneration_params *params = args;
    params->_result = (pnvmlDeviceGetGpuMaxPcieLinkGeneration
        ? pnvmlDeviceGetGpuMaxPcieLinkGeneration(params->device, params->maxLinkGenDevice)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMaxPcieLinkWidth)(nvmlDevice_t device, unsigned int *maxLinkWidth) = NULL;

static NTSTATUS wine_nvmlDeviceGetMaxPcieLinkWidth(void *args)
{
    struct nvmlDeviceGetMaxPcieLinkWidth_params *params = args;
    params->_result = (pnvmlDeviceGetMaxPcieLinkWidth
        ? pnvmlDeviceGetMaxPcieLinkWidth(params->device, params->maxLinkWidth)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCurrPcieLinkGeneration)(nvmlDevice_t device, unsigned int *currLinkGen) = NULL;

static NTSTATUS wine_nvmlDeviceGetCurrPcieLinkGeneration(void *args)
{
    struct nvmlDeviceGetCurrPcieLinkGeneration_params *params = args;
    params->_result = (pnvmlDeviceGetCurrPcieLinkGeneration
        ? pnvmlDeviceGetCurrPcieLinkGeneration(params->device, params->currLinkGen)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCurrPcieLinkWidth)(nvmlDevice_t device, unsigned int *currLinkWidth) = NULL;

static NTSTATUS wine_nvmlDeviceGetCurrPcieLinkWidth(void *args)
{
    struct nvmlDeviceGetCurrPcieLinkWidth_params *params = args;
    params->_result = (pnvmlDeviceGetCurrPcieLinkWidth
        ? pnvmlDeviceGetCurrPcieLinkWidth(params->device, params->currLinkWidth)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPcieThroughput)(nvmlDevice_t device, nvmlPcieUtilCounter_t counter, unsigned int *value) = NULL;

static NTSTATUS wine_nvmlDeviceGetPcieThroughput(void *args)
{
    struct nvmlDeviceGetPcieThroughput_params *params = args;
    params->_result = (pnvmlDeviceGetPcieThroughput
        ? pnvmlDeviceGetPcieThroughput(params->device, params->counter, params->value)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPcieReplayCounter)(nvmlDevice_t device, unsigned int *value) = NULL;

static NTSTATUS wine_nvmlDeviceGetPcieReplayCounter(void *args)
{
    struct nvmlDeviceGetPcieReplayCounter_params *params = args;
    params->_result = (pnvmlDeviceGetPcieReplayCounter
        ? pnvmlDeviceGetPcieReplayCounter(params->device, params->value)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetClockInfo)(nvmlDevice_t device, nvmlClockType_t type, unsigned int *clock) = NULL;

static NTSTATUS wine_nvmlDeviceGetClockInfo(void *args)
{
    struct nvmlDeviceGetClockInfo_params *params = args;
    params->_result = (pnvmlDeviceGetClockInfo
        ? pnvmlDeviceGetClockInfo(params->device, params->type, params->clock)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMaxClockInfo)(nvmlDevice_t device, nvmlClockType_t type, unsigned int *clock) = NULL;

static NTSTATUS wine_nvmlDeviceGetMaxClockInfo(void *args)
{
    struct nvmlDeviceGetMaxClockInfo_params *params = args;
    params->_result = (pnvmlDeviceGetMaxClockInfo
        ? pnvmlDeviceGetMaxClockInfo(params->device, params->type, params->clock)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGpcClkVfOffset)(nvmlDevice_t device, int *offset) = NULL;

static NTSTATUS wine_nvmlDeviceGetGpcClkVfOffset(void *args)
{
    struct nvmlDeviceGetGpcClkVfOffset_params *params = args;
    params->_result = (pnvmlDeviceGetGpcClkVfOffset
        ? pnvmlDeviceGetGpcClkVfOffset(params->device, params->offset)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetApplicationsClock)(nvmlDevice_t device, nvmlClockType_t clockType, unsigned int *clockMHz) = NULL;

static NTSTATUS wine_nvmlDeviceGetApplicationsClock(void *args)
{
    struct nvmlDeviceGetApplicationsClock_params *params = args;
    params->_result = (pnvmlDeviceGetApplicationsClock
        ? pnvmlDeviceGetApplicationsClock(params->device, params->clockType, params->clockMHz)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetDefaultApplicationsClock)(nvmlDevice_t device, nvmlClockType_t clockType, unsigned int *clockMHz) = NULL;

static NTSTATUS wine_nvmlDeviceGetDefaultApplicationsClock(void *args)
{
    struct nvmlDeviceGetDefaultApplicationsClock_params *params = args;
    params->_result = (pnvmlDeviceGetDefaultApplicationsClock
        ? pnvmlDeviceGetDefaultApplicationsClock(params->device, params->clockType, params->clockMHz)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetClock)(nvmlDevice_t device, nvmlClockType_t clockType, nvmlClockId_t clockId, unsigned int *clockMHz) = NULL;

static NTSTATUS wine_nvmlDeviceGetClock(void *args)
{
    struct nvmlDeviceGetClock_params *params = args;
    params->_result = (pnvmlDeviceGetClock
        ? pnvmlDeviceGetClock(params->device, params->clockType, params->clockId, params->clockMHz)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMaxCustomerBoostClock)(nvmlDevice_t device, nvmlClockType_t clockType, unsigned int *clockMHz) = NULL;

static NTSTATUS wine_nvmlDeviceGetMaxCustomerBoostClock(void *args)
{
    struct nvmlDeviceGetMaxCustomerBoostClock_params *params = args;
    params->_result = (pnvmlDeviceGetMaxCustomerBoostClock
        ? pnvmlDeviceGetMaxCustomerBoostClock(params->device, params->clockType, params->clockMHz)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSupportedMemoryClocks)(nvmlDevice_t device, unsigned int *count, unsigned int *clocksMHz) = NULL;

static NTSTATUS wine_nvmlDeviceGetSupportedMemoryClocks(void *args)
{
    struct nvmlDeviceGetSupportedMemoryClocks_params *params = args;
    params->_result = (pnvmlDeviceGetSupportedMemoryClocks
        ? pnvmlDeviceGetSupportedMemoryClocks(params->device, params->count, params->clocksMHz)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSupportedGraphicsClocks)(nvmlDevice_t device, unsigned int memoryClockMHz, unsigned int *count, unsigned int *clocksMHz) = NULL;

static NTSTATUS wine_nvmlDeviceGetSupportedGraphicsClocks(void *args)
{
    struct nvmlDeviceGetSupportedGraphicsClocks_params *params = args;
    params->_result = (pnvmlDeviceGetSupportedGraphicsClocks
        ? pnvmlDeviceGetSupportedGraphicsClocks(params->device, params->memoryClockMHz, params->count, params->clocksMHz)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetAutoBoostedClocksEnabled)(nvmlDevice_t device, nvmlEnableState_t *isEnabled, nvmlEnableState_t *defaultIsEnabled) = NULL;

static NTSTATUS wine_nvmlDeviceGetAutoBoostedClocksEnabled(void *args)
{
    struct nvmlDeviceGetAutoBoostedClocksEnabled_params *params = args;
    params->_result = (pnvmlDeviceGetAutoBoostedClocksEnabled
        ? pnvmlDeviceGetAutoBoostedClocksEnabled(params->device, params->isEnabled, params->defaultIsEnabled)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetFanSpeed)(nvmlDevice_t device, unsigned int *speed) = NULL;

static NTSTATUS wine_nvmlDeviceGetFanSpeed(void *args)
{
    struct nvmlDeviceGetFanSpeed_params *params = args;
    params->_result = (pnvmlDeviceGetFanSpeed
        ? pnvmlDeviceGetFanSpeed(params->device, params->speed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetFanSpeed_v2)(nvmlDevice_t device, unsigned int fan, unsigned int * speed) = NULL;

static NTSTATUS wine_nvmlDeviceGetFanSpeed_v2(void *args)
{
    struct nvmlDeviceGetFanSpeed_v2_params *params = args;
    params->_result = (pnvmlDeviceGetFanSpeed_v2
        ? pnvmlDeviceGetFanSpeed_v2(params->device, params->fan, params->speed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetFanSpeedRPM)(nvmlDevice_t device, nvmlFanSpeedInfo_t *fanSpeed) = NULL;

static NTSTATUS wine_nvmlDeviceGetFanSpeedRPM(void *args)
{
    struct nvmlDeviceGetFanSpeedRPM_params *params = args;
    params->_result = (pnvmlDeviceGetFanSpeedRPM
        ? pnvmlDeviceGetFanSpeedRPM(params->device, params->fanSpeed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetTargetFanSpeed)(nvmlDevice_t device, unsigned int fan, unsigned int *targetSpeed) = NULL;

static NTSTATUS wine_nvmlDeviceGetTargetFanSpeed(void *args)
{
    struct nvmlDeviceGetTargetFanSpeed_params *params = args;
    params->_result = (pnvmlDeviceGetTargetFanSpeed
        ? pnvmlDeviceGetTargetFanSpeed(params->device, params->fan, params->targetSpeed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMinMaxFanSpeed)(nvmlDevice_t device, unsigned int * minSpeed, unsigned int * maxSpeed) = NULL;

static NTSTATUS wine_nvmlDeviceGetMinMaxFanSpeed(void *args)
{
    struct nvmlDeviceGetMinMaxFanSpeed_params *params = args;
    params->_result = (pnvmlDeviceGetMinMaxFanSpeed
        ? pnvmlDeviceGetMinMaxFanSpeed(params->device, params->minSpeed, params->maxSpeed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetFanControlPolicy_v2)(nvmlDevice_t device, unsigned int fan, nvmlFanControlPolicy_t *policy) = NULL;

static NTSTATUS wine_nvmlDeviceGetFanControlPolicy_v2(void *args)
{
    struct nvmlDeviceGetFanControlPolicy_v2_params *params = args;
    params->_result = (pnvmlDeviceGetFanControlPolicy_v2
        ? pnvmlDeviceGetFanControlPolicy_v2(params->device, params->fan, params->policy)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNumFans)(nvmlDevice_t device, unsigned int *numFans) = NULL;

static NTSTATUS wine_nvmlDeviceGetNumFans(void *args)
{
    struct nvmlDeviceGetNumFans_params *params = args;
    params->_result = (pnvmlDeviceGetNumFans
        ? pnvmlDeviceGetNumFans(params->device, params->numFans)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetTemperature)(nvmlDevice_t device, nvmlTemperatureSensors_t sensorType, unsigned int *temp) = NULL;

static NTSTATUS wine_nvmlDeviceGetTemperature(void *args)
{
    struct nvmlDeviceGetTemperature_params *params = args;
    params->_result = (pnvmlDeviceGetTemperature
        ? pnvmlDeviceGetTemperature(params->device, params->sensorType, params->temp)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCoolerInfo)(nvmlDevice_t device, nvmlCoolerInfo_t *coolerInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetCoolerInfo(void *args)
{
    struct nvmlDeviceGetCoolerInfo_params *params = args;
    params->_result = (pnvmlDeviceGetCoolerInfo
        ? pnvmlDeviceGetCoolerInfo(params->device, params->coolerInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetTemperatureV)(nvmlDevice_t device, nvmlTemperature_t *temperature) = NULL;

static NTSTATUS wine_nvmlDeviceGetTemperatureV(void *args)
{
    struct nvmlDeviceGetTemperatureV_params *params = args;
    params->_result = (pnvmlDeviceGetTemperatureV
        ? pnvmlDeviceGetTemperatureV(params->device, params->temperature)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetTemperatureThreshold)(nvmlDevice_t device, nvmlTemperatureThresholds_t thresholdType, unsigned int *temp) = NULL;

static NTSTATUS wine_nvmlDeviceGetTemperatureThreshold(void *args)
{
    struct nvmlDeviceGetTemperatureThreshold_params *params = args;
    params->_result = (pnvmlDeviceGetTemperatureThreshold
        ? pnvmlDeviceGetTemperatureThreshold(params->device, params->thresholdType, params->temp)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMarginTemperature)(nvmlDevice_t device, nvmlMarginTemperature_t *marginTempInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetMarginTemperature(void *args)
{
    struct nvmlDeviceGetMarginTemperature_params *params = args;
    params->_result = (pnvmlDeviceGetMarginTemperature
        ? pnvmlDeviceGetMarginTemperature(params->device, params->marginTempInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetThermalSettings)(nvmlDevice_t device, unsigned int sensorIndex, nvmlGpuThermalSettings_t *pThermalSettings) = NULL;

static NTSTATUS wine_nvmlDeviceGetThermalSettings(void *args)
{
    struct nvmlDeviceGetThermalSettings_params *params = args;
    params->_result = (pnvmlDeviceGetThermalSettings
        ? pnvmlDeviceGetThermalSettings(params->device, params->sensorIndex, params->pThermalSettings)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPerformanceState)(nvmlDevice_t device, nvmlPstates_t *pState) = NULL;

static NTSTATUS wine_nvmlDeviceGetPerformanceState(void *args)
{
    struct nvmlDeviceGetPerformanceState_params *params = args;
    params->_result = (pnvmlDeviceGetPerformanceState
        ? pnvmlDeviceGetPerformanceState(params->device, params->pState)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCurrentClocksEventReasons)(nvmlDevice_t device, unsigned long long *clocksEventReasons) = NULL;

static NTSTATUS wine_nvmlDeviceGetCurrentClocksEventReasons(void *args)
{
    struct nvmlDeviceGetCurrentClocksEventReasons_params *params = args;
    params->_result = (pnvmlDeviceGetCurrentClocksEventReasons
        ? pnvmlDeviceGetCurrentClocksEventReasons(params->device, params->clocksEventReasons)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCurrentClocksThrottleReasons)(nvmlDevice_t device, unsigned long long *clocksThrottleReasons) = NULL;

static NTSTATUS wine_nvmlDeviceGetCurrentClocksThrottleReasons(void *args)
{
    struct nvmlDeviceGetCurrentClocksThrottleReasons_params *params = args;
    params->_result = (pnvmlDeviceGetCurrentClocksThrottleReasons
        ? pnvmlDeviceGetCurrentClocksThrottleReasons(params->device, params->clocksThrottleReasons)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSupportedClocksEventReasons)(nvmlDevice_t device, unsigned long long *supportedClocksEventReasons) = NULL;

static NTSTATUS wine_nvmlDeviceGetSupportedClocksEventReasons(void *args)
{
    struct nvmlDeviceGetSupportedClocksEventReasons_params *params = args;
    params->_result = (pnvmlDeviceGetSupportedClocksEventReasons
        ? pnvmlDeviceGetSupportedClocksEventReasons(params->device, params->supportedClocksEventReasons)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSupportedClocksThrottleReasons)(nvmlDevice_t device, unsigned long long *supportedClocksThrottleReasons) = NULL;

static NTSTATUS wine_nvmlDeviceGetSupportedClocksThrottleReasons(void *args)
{
    struct nvmlDeviceGetSupportedClocksThrottleReasons_params *params = args;
    params->_result = (pnvmlDeviceGetSupportedClocksThrottleReasons
        ? pnvmlDeviceGetSupportedClocksThrottleReasons(params->device, params->supportedClocksThrottleReasons)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPowerState)(nvmlDevice_t device, nvmlPstates_t *pState) = NULL;

static NTSTATUS wine_nvmlDeviceGetPowerState(void *args)
{
    struct nvmlDeviceGetPowerState_params *params = args;
    params->_result = (pnvmlDeviceGetPowerState
        ? pnvmlDeviceGetPowerState(params->device, params->pState)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetDynamicPstatesInfo)(nvmlDevice_t device, nvmlGpuDynamicPstatesInfo_t *pDynamicPstatesInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetDynamicPstatesInfo(void *args)
{
    struct nvmlDeviceGetDynamicPstatesInfo_params *params = args;
    params->_result = (pnvmlDeviceGetDynamicPstatesInfo
        ? pnvmlDeviceGetDynamicPstatesInfo(params->device, params->pDynamicPstatesInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMemClkVfOffset)(nvmlDevice_t device, int *offset) = NULL;

static NTSTATUS wine_nvmlDeviceGetMemClkVfOffset(void *args)
{
    struct nvmlDeviceGetMemClkVfOffset_params *params = args;
    params->_result = (pnvmlDeviceGetMemClkVfOffset
        ? pnvmlDeviceGetMemClkVfOffset(params->device, params->offset)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMinMaxClockOfPState)(nvmlDevice_t device, nvmlClockType_t type, nvmlPstates_t pstate, unsigned int * minClockMHz, unsigned int * maxClockMHz) = NULL;

static NTSTATUS wine_nvmlDeviceGetMinMaxClockOfPState(void *args)
{
    struct nvmlDeviceGetMinMaxClockOfPState_params *params = args;
    params->_result = (pnvmlDeviceGetMinMaxClockOfPState
        ? pnvmlDeviceGetMinMaxClockOfPState(params->device, params->type, params->pstate, params->minClockMHz, params->maxClockMHz)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSupportedPerformanceStates)(nvmlDevice_t device, nvmlPstates_t *pstates, unsigned int size) = NULL;

static NTSTATUS wine_nvmlDeviceGetSupportedPerformanceStates(void *args)
{
    struct nvmlDeviceGetSupportedPerformanceStates_params *params = args;
    params->_result = (pnvmlDeviceGetSupportedPerformanceStates
        ? pnvmlDeviceGetSupportedPerformanceStates(params->device, params->pstates, params->size)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGpcClkMinMaxVfOffset)(nvmlDevice_t device, int *minOffset, int *maxOffset) = NULL;

static NTSTATUS wine_nvmlDeviceGetGpcClkMinMaxVfOffset(void *args)
{
    struct nvmlDeviceGetGpcClkMinMaxVfOffset_params *params = args;
    params->_result = (pnvmlDeviceGetGpcClkMinMaxVfOffset
        ? pnvmlDeviceGetGpcClkMinMaxVfOffset(params->device, params->minOffset, params->maxOffset)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMemClkMinMaxVfOffset)(nvmlDevice_t device, int *minOffset, int *maxOffset) = NULL;

static NTSTATUS wine_nvmlDeviceGetMemClkMinMaxVfOffset(void *args)
{
    struct nvmlDeviceGetMemClkMinMaxVfOffset_params *params = args;
    params->_result = (pnvmlDeviceGetMemClkMinMaxVfOffset
        ? pnvmlDeviceGetMemClkMinMaxVfOffset(params->device, params->minOffset, params->maxOffset)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetClockOffsets)(nvmlDevice_t device, nvmlClockOffset_t *info) = NULL;

static NTSTATUS wine_nvmlDeviceGetClockOffsets(void *args)
{
    struct nvmlDeviceGetClockOffsets_params *params = args;
    params->_result = (pnvmlDeviceGetClockOffsets
        ? pnvmlDeviceGetClockOffsets(params->device, params->info)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetClockOffsets)(nvmlDevice_t device, nvmlClockOffset_t *info) = NULL;

static NTSTATUS wine_nvmlDeviceSetClockOffsets(void *args)
{
    struct nvmlDeviceSetClockOffsets_params *params = args;
    params->_result = (pnvmlDeviceSetClockOffsets
        ? pnvmlDeviceSetClockOffsets(params->device, params->info)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPerformanceModes)(nvmlDevice_t device, nvmlDevicePerfModes_t *perfModes) = NULL;

static NTSTATUS wine_nvmlDeviceGetPerformanceModes(void *args)
{
    struct nvmlDeviceGetPerformanceModes_params *params = args;
    params->_result = (pnvmlDeviceGetPerformanceModes
        ? pnvmlDeviceGetPerformanceModes(params->device, params->perfModes)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCurrentClockFreqs)(nvmlDevice_t device, nvmlDeviceCurrentClockFreqs_t *currentClockFreqs) = NULL;

static NTSTATUS wine_nvmlDeviceGetCurrentClockFreqs(void *args)
{
    struct nvmlDeviceGetCurrentClockFreqs_params *params = args;
    params->_result = (pnvmlDeviceGetCurrentClockFreqs
        ? pnvmlDeviceGetCurrentClockFreqs(params->device, params->currentClockFreqs)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPowerManagementMode)(nvmlDevice_t device, nvmlEnableState_t *mode) = NULL;

static NTSTATUS wine_nvmlDeviceGetPowerManagementMode(void *args)
{
    struct nvmlDeviceGetPowerManagementMode_params *params = args;
    params->_result = (pnvmlDeviceGetPowerManagementMode
        ? pnvmlDeviceGetPowerManagementMode(params->device, params->mode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPowerManagementLimit)(nvmlDevice_t device, unsigned int *limit) = NULL;

static NTSTATUS wine_nvmlDeviceGetPowerManagementLimit(void *args)
{
    struct nvmlDeviceGetPowerManagementLimit_params *params = args;
    params->_result = (pnvmlDeviceGetPowerManagementLimit
        ? pnvmlDeviceGetPowerManagementLimit(params->device, params->limit)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPowerManagementLimitConstraints)(nvmlDevice_t device, unsigned int *minLimit, unsigned int *maxLimit) = NULL;

static NTSTATUS wine_nvmlDeviceGetPowerManagementLimitConstraints(void *args)
{
    struct nvmlDeviceGetPowerManagementLimitConstraints_params *params = args;
    params->_result = (pnvmlDeviceGetPowerManagementLimitConstraints
        ? pnvmlDeviceGetPowerManagementLimitConstraints(params->device, params->minLimit, params->maxLimit)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPowerManagementDefaultLimit)(nvmlDevice_t device, unsigned int *defaultLimit) = NULL;

static NTSTATUS wine_nvmlDeviceGetPowerManagementDefaultLimit(void *args)
{
    struct nvmlDeviceGetPowerManagementDefaultLimit_params *params = args;
    params->_result = (pnvmlDeviceGetPowerManagementDefaultLimit
        ? pnvmlDeviceGetPowerManagementDefaultLimit(params->device, params->defaultLimit)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPowerUsage)(nvmlDevice_t device, unsigned int *power) = NULL;

static NTSTATUS wine_nvmlDeviceGetPowerUsage(void *args)
{
    struct nvmlDeviceGetPowerUsage_params *params = args;
    params->_result = (pnvmlDeviceGetPowerUsage
        ? pnvmlDeviceGetPowerUsage(params->device, params->power)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPowerMizerMode_v1)(nvmlDevice_t device, nvmlDevicePowerMizerModes_v1_t *powerMizerMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetPowerMizerMode_v1(void *args)
{
    struct nvmlDeviceGetPowerMizerMode_v1_params *params = args;
    params->_result = (pnvmlDeviceGetPowerMizerMode_v1
        ? pnvmlDeviceGetPowerMizerMode_v1(params->device, params->powerMizerMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetPowerMizerMode_v1)(nvmlDevice_t device, nvmlDevicePowerMizerModes_v1_t *powerMizerMode) = NULL;

static NTSTATUS wine_nvmlDeviceSetPowerMizerMode_v1(void *args)
{
    struct nvmlDeviceSetPowerMizerMode_v1_params *params = args;
    params->_result = (pnvmlDeviceSetPowerMizerMode_v1
        ? pnvmlDeviceSetPowerMizerMode_v1(params->device, params->powerMizerMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetTotalEnergyConsumption)(nvmlDevice_t device, unsigned long long *energy) = NULL;

static NTSTATUS wine_nvmlDeviceGetTotalEnergyConsumption(void *args)
{
    struct nvmlDeviceGetTotalEnergyConsumption_params *params = args;
    params->_result = (pnvmlDeviceGetTotalEnergyConsumption
        ? pnvmlDeviceGetTotalEnergyConsumption(params->device, params->energy)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetEnforcedPowerLimit)(nvmlDevice_t device, unsigned int *limit) = NULL;

static NTSTATUS wine_nvmlDeviceGetEnforcedPowerLimit(void *args)
{
    struct nvmlDeviceGetEnforcedPowerLimit_params *params = args;
    params->_result = (pnvmlDeviceGetEnforcedPowerLimit
        ? pnvmlDeviceGetEnforcedPowerLimit(params->device, params->limit)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGpuOperationMode)(nvmlDevice_t device, nvmlGpuOperationMode_t *current, nvmlGpuOperationMode_t *pending) = NULL;

static NTSTATUS wine_nvmlDeviceGetGpuOperationMode(void *args)
{
    struct nvmlDeviceGetGpuOperationMode_params *params = args;
    params->_result = (pnvmlDeviceGetGpuOperationMode
        ? pnvmlDeviceGetGpuOperationMode(params->device, params->current, params->pending)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMemoryInfo)(nvmlDevice_t device, nvmlMemory_t *memory) = NULL;

static NTSTATUS wine_nvmlDeviceGetMemoryInfo(void *args)
{
    struct nvmlDeviceGetMemoryInfo_params *params = args;
    params->_result = (pnvmlDeviceGetMemoryInfo
        ? pnvmlDeviceGetMemoryInfo(params->device, params->memory)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMemoryInfo_v2)(nvmlDevice_t device, nvmlMemory_v2_t *memory) = NULL;

static NTSTATUS wine_nvmlDeviceGetMemoryInfo_v2(void *args)
{
    struct nvmlDeviceGetMemoryInfo_v2_params *params = args;
    params->_result = (pnvmlDeviceGetMemoryInfo_v2
        ? pnvmlDeviceGetMemoryInfo_v2(params->device, params->memory)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetComputeMode)(nvmlDevice_t device, nvmlComputeMode_t *mode) = NULL;

static NTSTATUS wine_nvmlDeviceGetComputeMode(void *args)
{
    struct nvmlDeviceGetComputeMode_params *params = args;
    params->_result = (pnvmlDeviceGetComputeMode
        ? pnvmlDeviceGetComputeMode(params->device, params->mode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCudaComputeCapability)(nvmlDevice_t device, int *major, int *minor) = NULL;

static NTSTATUS wine_nvmlDeviceGetCudaComputeCapability(void *args)
{
    struct nvmlDeviceGetCudaComputeCapability_params *params = args;
    params->_result = (pnvmlDeviceGetCudaComputeCapability
        ? pnvmlDeviceGetCudaComputeCapability(params->device, params->major, params->minor)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetDramEncryptionMode)(nvmlDevice_t device, nvmlDramEncryptionInfo_t *current, nvmlDramEncryptionInfo_t *pending) = NULL;

static NTSTATUS wine_nvmlDeviceGetDramEncryptionMode(void *args)
{
    struct nvmlDeviceGetDramEncryptionMode_params *params = args;
    params->_result = (pnvmlDeviceGetDramEncryptionMode
        ? pnvmlDeviceGetDramEncryptionMode(params->device, params->current, params->pending)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetDramEncryptionMode)(nvmlDevice_t device, const nvmlDramEncryptionInfo_t *dramEncryption) = NULL;

static NTSTATUS wine_nvmlDeviceSetDramEncryptionMode(void *args)
{
    struct nvmlDeviceSetDramEncryptionMode_params *params = args;
    params->_result = (pnvmlDeviceSetDramEncryptionMode
        ? pnvmlDeviceSetDramEncryptionMode(params->device, params->dramEncryption)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetEccMode)(nvmlDevice_t device, nvmlEnableState_t *current, nvmlEnableState_t *pending) = NULL;

static NTSTATUS wine_nvmlDeviceGetEccMode(void *args)
{
    struct nvmlDeviceGetEccMode_params *params = args;
    params->_result = (pnvmlDeviceGetEccMode
        ? pnvmlDeviceGetEccMode(params->device, params->current, params->pending)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetDefaultEccMode)(nvmlDevice_t device, nvmlEnableState_t *defaultMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetDefaultEccMode(void *args)
{
    struct nvmlDeviceGetDefaultEccMode_params *params = args;
    params->_result = (pnvmlDeviceGetDefaultEccMode
        ? pnvmlDeviceGetDefaultEccMode(params->device, params->defaultMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetBoardId)(nvmlDevice_t device, unsigned int *boardId) = NULL;

static NTSTATUS wine_nvmlDeviceGetBoardId(void *args)
{
    struct nvmlDeviceGetBoardId_params *params = args;
    params->_result = (pnvmlDeviceGetBoardId
        ? pnvmlDeviceGetBoardId(params->device, params->boardId)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMultiGpuBoard)(nvmlDevice_t device, unsigned int *multiGpuBool) = NULL;

static NTSTATUS wine_nvmlDeviceGetMultiGpuBoard(void *args)
{
    struct nvmlDeviceGetMultiGpuBoard_params *params = args;
    params->_result = (pnvmlDeviceGetMultiGpuBoard
        ? pnvmlDeviceGetMultiGpuBoard(params->device, params->multiGpuBool)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetTotalEccErrors)(nvmlDevice_t device, nvmlMemoryErrorType_t errorType, nvmlEccCounterType_t counterType, unsigned long long *eccCounts) = NULL;

static NTSTATUS wine_nvmlDeviceGetTotalEccErrors(void *args)
{
    struct nvmlDeviceGetTotalEccErrors_params *params = args;
    params->_result = (pnvmlDeviceGetTotalEccErrors
        ? pnvmlDeviceGetTotalEccErrors(params->device, params->errorType, params->counterType, params->eccCounts)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetDetailedEccErrors)(nvmlDevice_t device, nvmlMemoryErrorType_t errorType, nvmlEccCounterType_t counterType, nvmlEccErrorCounts_t *eccCounts) = NULL;

static NTSTATUS wine_nvmlDeviceGetDetailedEccErrors(void *args)
{
    struct nvmlDeviceGetDetailedEccErrors_params *params = args;
    params->_result = (pnvmlDeviceGetDetailedEccErrors
        ? pnvmlDeviceGetDetailedEccErrors(params->device, params->errorType, params->counterType, params->eccCounts)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMemoryErrorCounter)(nvmlDevice_t device, nvmlMemoryErrorType_t errorType, nvmlEccCounterType_t counterType, nvmlMemoryLocation_t locationType, unsigned long long *count) = NULL;

static NTSTATUS wine_nvmlDeviceGetMemoryErrorCounter(void *args)
{
    struct nvmlDeviceGetMemoryErrorCounter_params *params = args;
    params->_result = (pnvmlDeviceGetMemoryErrorCounter
        ? pnvmlDeviceGetMemoryErrorCounter(params->device, params->errorType, params->counterType, params->locationType, params->count)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetUtilizationRates)(nvmlDevice_t device, nvmlUtilization_t *utilization) = NULL;

static NTSTATUS wine_nvmlDeviceGetUtilizationRates(void *args)
{
    struct nvmlDeviceGetUtilizationRates_params *params = args;
    params->_result = (pnvmlDeviceGetUtilizationRates
        ? pnvmlDeviceGetUtilizationRates(params->device, params->utilization)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetEncoderUtilization)(nvmlDevice_t device, unsigned int *utilization, unsigned int *samplingPeriodUs) = NULL;

static NTSTATUS wine_nvmlDeviceGetEncoderUtilization(void *args)
{
    struct nvmlDeviceGetEncoderUtilization_params *params = args;
    params->_result = (pnvmlDeviceGetEncoderUtilization
        ? pnvmlDeviceGetEncoderUtilization(params->device, params->utilization, params->samplingPeriodUs)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetEncoderCapacity)(nvmlDevice_t device, nvmlEncoderType_t encoderQueryType, unsigned int *encoderCapacity) = NULL;

static NTSTATUS wine_nvmlDeviceGetEncoderCapacity(void *args)
{
    struct nvmlDeviceGetEncoderCapacity_params *params = args;
    params->_result = (pnvmlDeviceGetEncoderCapacity
        ? pnvmlDeviceGetEncoderCapacity(params->device, params->encoderQueryType, params->encoderCapacity)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetEncoderStats)(nvmlDevice_t device, unsigned int *sessionCount, unsigned int *averageFps, unsigned int *averageLatency) = NULL;

static NTSTATUS wine_nvmlDeviceGetEncoderStats(void *args)
{
    struct nvmlDeviceGetEncoderStats_params *params = args;
    params->_result = (pnvmlDeviceGetEncoderStats
        ? pnvmlDeviceGetEncoderStats(params->device, params->sessionCount, params->averageFps, params->averageLatency)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetEncoderSessions)(nvmlDevice_t device, unsigned int *sessionCount, nvmlEncoderSessionInfo_t *sessionInfos) = NULL;

static NTSTATUS wine_nvmlDeviceGetEncoderSessions(void *args)
{
    struct nvmlDeviceGetEncoderSessions_params *params = args;
    params->_result = (pnvmlDeviceGetEncoderSessions
        ? pnvmlDeviceGetEncoderSessions(params->device, params->sessionCount, params->sessionInfos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetDecoderUtilization)(nvmlDevice_t device, unsigned int *utilization, unsigned int *samplingPeriodUs) = NULL;

static NTSTATUS wine_nvmlDeviceGetDecoderUtilization(void *args)
{
    struct nvmlDeviceGetDecoderUtilization_params *params = args;
    params->_result = (pnvmlDeviceGetDecoderUtilization
        ? pnvmlDeviceGetDecoderUtilization(params->device, params->utilization, params->samplingPeriodUs)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetJpgUtilization)(nvmlDevice_t device, unsigned int *utilization, unsigned int *samplingPeriodUs) = NULL;

static NTSTATUS wine_nvmlDeviceGetJpgUtilization(void *args)
{
    struct nvmlDeviceGetJpgUtilization_params *params = args;
    params->_result = (pnvmlDeviceGetJpgUtilization
        ? pnvmlDeviceGetJpgUtilization(params->device, params->utilization, params->samplingPeriodUs)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetOfaUtilization)(nvmlDevice_t device, unsigned int *utilization, unsigned int *samplingPeriodUs) = NULL;

static NTSTATUS wine_nvmlDeviceGetOfaUtilization(void *args)
{
    struct nvmlDeviceGetOfaUtilization_params *params = args;
    params->_result = (pnvmlDeviceGetOfaUtilization
        ? pnvmlDeviceGetOfaUtilization(params->device, params->utilization, params->samplingPeriodUs)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetFBCStats)(nvmlDevice_t device, nvmlFBCStats_t *fbcStats) = NULL;

static NTSTATUS wine_nvmlDeviceGetFBCStats(void *args)
{
    struct nvmlDeviceGetFBCStats_params *params = args;
    params->_result = (pnvmlDeviceGetFBCStats
        ? pnvmlDeviceGetFBCStats(params->device, params->fbcStats)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetFBCSessions)(nvmlDevice_t device, unsigned int *sessionCount, nvmlFBCSessionInfo_t *sessionInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetFBCSessions(void *args)
{
    struct nvmlDeviceGetFBCSessions_params *params = args;
    params->_result = (pnvmlDeviceGetFBCSessions
        ? pnvmlDeviceGetFBCSessions(params->device, params->sessionCount, params->sessionInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVbiosVersion)(nvmlDevice_t device, char *version, unsigned int length) = NULL;

static NTSTATUS wine_nvmlDeviceGetVbiosVersion(void *args)
{
    struct nvmlDeviceGetVbiosVersion_params *params = args;
    params->_result = (pnvmlDeviceGetVbiosVersion
        ? pnvmlDeviceGetVbiosVersion(params->device, params->version, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetBridgeChipInfo)(nvmlDevice_t device, nvmlBridgeChipHierarchy_t *bridgeHierarchy) = NULL;

static NTSTATUS wine_nvmlDeviceGetBridgeChipInfo(void *args)
{
    struct nvmlDeviceGetBridgeChipInfo_params *params = args;
    params->_result = (pnvmlDeviceGetBridgeChipInfo
        ? pnvmlDeviceGetBridgeChipInfo(params->device, params->bridgeHierarchy)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetComputeRunningProcesses_v3)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetComputeRunningProcesses_v3(void *args)
{
    struct nvmlDeviceGetComputeRunningProcesses_v3_params *params = args;
    params->_result = (pnvmlDeviceGetComputeRunningProcesses_v3
        ? pnvmlDeviceGetComputeRunningProcesses_v3(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGraphicsRunningProcesses_v3)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetGraphicsRunningProcesses_v3(void *args)
{
    struct nvmlDeviceGetGraphicsRunningProcesses_v3_params *params = args;
    params->_result = (pnvmlDeviceGetGraphicsRunningProcesses_v3
        ? pnvmlDeviceGetGraphicsRunningProcesses_v3(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMPSComputeRunningProcesses_v3)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetMPSComputeRunningProcesses_v3(void *args)
{
    struct nvmlDeviceGetMPSComputeRunningProcesses_v3_params *params = args;
    params->_result = (pnvmlDeviceGetMPSComputeRunningProcesses_v3
        ? pnvmlDeviceGetMPSComputeRunningProcesses_v3(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetRunningProcessDetailList)(nvmlDevice_t device, nvmlProcessDetailList_t *plist) = NULL;

static NTSTATUS wine_nvmlDeviceGetRunningProcessDetailList(void *args)
{
    struct nvmlDeviceGetRunningProcessDetailList_params *params = args;
    params->_result = (pnvmlDeviceGetRunningProcessDetailList
        ? pnvmlDeviceGetRunningProcessDetailList(params->device, params->plist)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceOnSameBoard)(nvmlDevice_t device1, nvmlDevice_t device2, int *onSameBoard) = NULL;

static NTSTATUS wine_nvmlDeviceOnSameBoard(void *args)
{
    struct nvmlDeviceOnSameBoard_params *params = args;
    params->_result = (pnvmlDeviceOnSameBoard
        ? pnvmlDeviceOnSameBoard(params->device1, params->device2, params->onSameBoard)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetAPIRestriction)(nvmlDevice_t device, nvmlRestrictedAPI_t apiType, nvmlEnableState_t *isRestricted) = NULL;

static NTSTATUS wine_nvmlDeviceGetAPIRestriction(void *args)
{
    struct nvmlDeviceGetAPIRestriction_params *params = args;
    params->_result = (pnvmlDeviceGetAPIRestriction
        ? pnvmlDeviceGetAPIRestriction(params->device, params->apiType, params->isRestricted)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSamples)(nvmlDevice_t device, nvmlSamplingType_t type, unsigned long long lastSeenTimeStamp, nvmlValueType_t *sampleValType, unsigned int *sampleCount, nvmlSample_t *samples) = NULL;

static NTSTATUS wine_nvmlDeviceGetSamples(void *args)
{
    struct nvmlDeviceGetSamples_params *params = args;
    params->_result = (pnvmlDeviceGetSamples
        ? pnvmlDeviceGetSamples(params->device, params->type, params->lastSeenTimeStamp, params->sampleValType, params->sampleCount, params->samples)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetBAR1MemoryInfo)(nvmlDevice_t device, nvmlBAR1Memory_t *bar1Memory) = NULL;

static NTSTATUS wine_nvmlDeviceGetBAR1MemoryInfo(void *args)
{
    struct nvmlDeviceGetBAR1MemoryInfo_params *params = args;
    params->_result = (pnvmlDeviceGetBAR1MemoryInfo
        ? pnvmlDeviceGetBAR1MemoryInfo(params->device, params->bar1Memory)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetViolationStatus)(nvmlDevice_t device, nvmlPerfPolicyType_t perfPolicyType, nvmlViolationTime_t *violTime) = NULL;

static NTSTATUS wine_nvmlDeviceGetViolationStatus(void *args)
{
    struct nvmlDeviceGetViolationStatus_params *params = args;
    params->_result = (pnvmlDeviceGetViolationStatus
        ? pnvmlDeviceGetViolationStatus(params->device, params->perfPolicyType, params->violTime)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetIrqNum)(nvmlDevice_t device, unsigned int *irqNum) = NULL;

static NTSTATUS wine_nvmlDeviceGetIrqNum(void *args)
{
    struct nvmlDeviceGetIrqNum_params *params = args;
    params->_result = (pnvmlDeviceGetIrqNum
        ? pnvmlDeviceGetIrqNum(params->device, params->irqNum)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNumGpuCores)(nvmlDevice_t device, unsigned int *numCores) = NULL;

static NTSTATUS wine_nvmlDeviceGetNumGpuCores(void *args)
{
    struct nvmlDeviceGetNumGpuCores_params *params = args;
    params->_result = (pnvmlDeviceGetNumGpuCores
        ? pnvmlDeviceGetNumGpuCores(params->device, params->numCores)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPowerSource)(nvmlDevice_t device, nvmlPowerSource_t *powerSource) = NULL;

static NTSTATUS wine_nvmlDeviceGetPowerSource(void *args)
{
    struct nvmlDeviceGetPowerSource_params *params = args;
    params->_result = (pnvmlDeviceGetPowerSource
        ? pnvmlDeviceGetPowerSource(params->device, params->powerSource)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMemoryBusWidth)(nvmlDevice_t device, unsigned int *busWidth) = NULL;

static NTSTATUS wine_nvmlDeviceGetMemoryBusWidth(void *args)
{
    struct nvmlDeviceGetMemoryBusWidth_params *params = args;
    params->_result = (pnvmlDeviceGetMemoryBusWidth
        ? pnvmlDeviceGetMemoryBusWidth(params->device, params->busWidth)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPcieLinkMaxSpeed)(nvmlDevice_t device, unsigned int *maxSpeed) = NULL;

static NTSTATUS wine_nvmlDeviceGetPcieLinkMaxSpeed(void *args)
{
    struct nvmlDeviceGetPcieLinkMaxSpeed_params *params = args;
    params->_result = (pnvmlDeviceGetPcieLinkMaxSpeed
        ? pnvmlDeviceGetPcieLinkMaxSpeed(params->device, params->maxSpeed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPcieSpeed)(nvmlDevice_t device, unsigned int *pcieSpeed) = NULL;

static NTSTATUS wine_nvmlDeviceGetPcieSpeed(void *args)
{
    struct nvmlDeviceGetPcieSpeed_params *params = args;
    params->_result = (pnvmlDeviceGetPcieSpeed
        ? pnvmlDeviceGetPcieSpeed(params->device, params->pcieSpeed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetAdaptiveClockInfoStatus)(nvmlDevice_t device, unsigned int *adaptiveClockStatus) = NULL;

static NTSTATUS wine_nvmlDeviceGetAdaptiveClockInfoStatus(void *args)
{
    struct nvmlDeviceGetAdaptiveClockInfoStatus_params *params = args;
    params->_result = (pnvmlDeviceGetAdaptiveClockInfoStatus
        ? pnvmlDeviceGetAdaptiveClockInfoStatus(params->device, params->adaptiveClockStatus)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetBusType)(nvmlDevice_t device, nvmlBusType_t *type) = NULL;

static NTSTATUS wine_nvmlDeviceGetBusType(void *args)
{
    struct nvmlDeviceGetBusType_params *params = args;
    params->_result = (pnvmlDeviceGetBusType
        ? pnvmlDeviceGetBusType(params->device, params->type)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGpuFabricInfo)(nvmlDevice_t device, nvmlGpuFabricInfo_t *gpuFabricInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetGpuFabricInfo(void *args)
{
    struct nvmlDeviceGetGpuFabricInfo_params *params = args;
    params->_result = (pnvmlDeviceGetGpuFabricInfo
        ? pnvmlDeviceGetGpuFabricInfo(params->device, params->gpuFabricInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGpuFabricInfoV)(nvmlDevice_t device, nvmlGpuFabricInfoV_t *gpuFabricInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetGpuFabricInfoV(void *args)
{
    struct nvmlDeviceGetGpuFabricInfoV_params *params = args;
    params->_result = (pnvmlDeviceGetGpuFabricInfoV
        ? pnvmlDeviceGetGpuFabricInfoV(params->device, params->gpuFabricInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetConfComputeCapabilities)(nvmlConfComputeSystemCaps_t *capabilities) = NULL;

static NTSTATUS wine_nvmlSystemGetConfComputeCapabilities(void *args)
{
    struct nvmlSystemGetConfComputeCapabilities_params *params = args;
    params->_result = (pnvmlSystemGetConfComputeCapabilities
        ? pnvmlSystemGetConfComputeCapabilities(params->capabilities)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetConfComputeState)(nvmlConfComputeSystemState_t *state) = NULL;

static NTSTATUS wine_nvmlSystemGetConfComputeState(void *args)
{
    struct nvmlSystemGetConfComputeState_params *params = args;
    params->_result = (pnvmlSystemGetConfComputeState
        ? pnvmlSystemGetConfComputeState(params->state)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetConfComputeMemSizeInfo)(nvmlDevice_t device, nvmlConfComputeMemSizeInfo_t *memInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetConfComputeMemSizeInfo(void *args)
{
    struct nvmlDeviceGetConfComputeMemSizeInfo_params *params = args;
    params->_result = (pnvmlDeviceGetConfComputeMemSizeInfo
        ? pnvmlDeviceGetConfComputeMemSizeInfo(params->device, params->memInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetConfComputeGpusReadyState)(unsigned int *isAcceptingWork) = NULL;

static NTSTATUS wine_nvmlSystemGetConfComputeGpusReadyState(void *args)
{
    struct nvmlSystemGetConfComputeGpusReadyState_params *params = args;
    params->_result = (pnvmlSystemGetConfComputeGpusReadyState
        ? pnvmlSystemGetConfComputeGpusReadyState(params->isAcceptingWork)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetConfComputeProtectedMemoryUsage)(nvmlDevice_t device, nvmlMemory_t *memory) = NULL;

static NTSTATUS wine_nvmlDeviceGetConfComputeProtectedMemoryUsage(void *args)
{
    struct nvmlDeviceGetConfComputeProtectedMemoryUsage_params *params = args;
    params->_result = (pnvmlDeviceGetConfComputeProtectedMemoryUsage
        ? pnvmlDeviceGetConfComputeProtectedMemoryUsage(params->device, params->memory)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetConfComputeGpuCertificate)(nvmlDevice_t device, nvmlConfComputeGpuCertificate_t *gpuCert) = NULL;

static NTSTATUS wine_nvmlDeviceGetConfComputeGpuCertificate(void *args)
{
    struct nvmlDeviceGetConfComputeGpuCertificate_params *params = args;
    params->_result = (pnvmlDeviceGetConfComputeGpuCertificate
        ? pnvmlDeviceGetConfComputeGpuCertificate(params->device, params->gpuCert)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetConfComputeGpuAttestationReport)(nvmlDevice_t device, nvmlConfComputeGpuAttestationReport_t *gpuAtstReport) = NULL;

static NTSTATUS wine_nvmlDeviceGetConfComputeGpuAttestationReport(void *args)
{
    struct nvmlDeviceGetConfComputeGpuAttestationReport_params *params = args;
    params->_result = (pnvmlDeviceGetConfComputeGpuAttestationReport
        ? pnvmlDeviceGetConfComputeGpuAttestationReport(params->device, params->gpuAtstReport)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetConfComputeKeyRotationThresholdInfo)(nvmlConfComputeGetKeyRotationThresholdInfo_t *pKeyRotationThrInfo) = NULL;

static NTSTATUS wine_nvmlSystemGetConfComputeKeyRotationThresholdInfo(void *args)
{
    struct nvmlSystemGetConfComputeKeyRotationThresholdInfo_params *params = args;
    params->_result = (pnvmlSystemGetConfComputeKeyRotationThresholdInfo
        ? pnvmlSystemGetConfComputeKeyRotationThresholdInfo(params->pKeyRotationThrInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetConfComputeUnprotectedMemSize)(nvmlDevice_t device, unsigned long long sizeKiB) = NULL;

static NTSTATUS wine_nvmlDeviceSetConfComputeUnprotectedMemSize(void *args)
{
    struct nvmlDeviceSetConfComputeUnprotectedMemSize_params *params = args;
    params->_result = (pnvmlDeviceSetConfComputeUnprotectedMemSize
        ? pnvmlDeviceSetConfComputeUnprotectedMemSize(params->device, params->sizeKiB)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemSetConfComputeGpusReadyState)(unsigned int isAcceptingWork) = NULL;

static NTSTATUS wine_nvmlSystemSetConfComputeGpusReadyState(void *args)
{
    struct nvmlSystemSetConfComputeGpusReadyState_params *params = args;
    params->_result = (pnvmlSystemSetConfComputeGpusReadyState
        ? pnvmlSystemSetConfComputeGpusReadyState(params->isAcceptingWork)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemSetConfComputeKeyRotationThresholdInfo)(nvmlConfComputeSetKeyRotationThresholdInfo_t *pKeyRotationThrInfo) = NULL;

static NTSTATUS wine_nvmlSystemSetConfComputeKeyRotationThresholdInfo(void *args)
{
    struct nvmlSystemSetConfComputeKeyRotationThresholdInfo_params *params = args;
    params->_result = (pnvmlSystemSetConfComputeKeyRotationThresholdInfo
        ? pnvmlSystemSetConfComputeKeyRotationThresholdInfo(params->pKeyRotationThrInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetConfComputeSettings)(nvmlSystemConfComputeSettings_t *settings) = NULL;

static NTSTATUS wine_nvmlSystemGetConfComputeSettings(void *args)
{
    struct nvmlSystemGetConfComputeSettings_params *params = args;
    params->_result = (pnvmlSystemGetConfComputeSettings
        ? pnvmlSystemGetConfComputeSettings(params->settings)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGspFirmwareVersion)(nvmlDevice_t device, char *version) = NULL;

static NTSTATUS wine_nvmlDeviceGetGspFirmwareVersion(void *args)
{
    struct nvmlDeviceGetGspFirmwareVersion_params *params = args;
    params->_result = (pnvmlDeviceGetGspFirmwareVersion
        ? pnvmlDeviceGetGspFirmwareVersion(params->device, params->version)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGspFirmwareMode)(nvmlDevice_t device, unsigned int *isEnabled, unsigned int *defaultMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetGspFirmwareMode(void *args)
{
    struct nvmlDeviceGetGspFirmwareMode_params *params = args;
    params->_result = (pnvmlDeviceGetGspFirmwareMode
        ? pnvmlDeviceGetGspFirmwareMode(params->device, params->isEnabled, params->defaultMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSramEccErrorStatus)(nvmlDevice_t device, nvmlEccSramErrorStatus_t *status) = NULL;

static NTSTATUS wine_nvmlDeviceGetSramEccErrorStatus(void *args)
{
    struct nvmlDeviceGetSramEccErrorStatus_params *params = args;
    params->_result = (pnvmlDeviceGetSramEccErrorStatus
        ? pnvmlDeviceGetSramEccErrorStatus(params->device, params->status)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetPowerManagementLimit_v2)(nvmlDevice_t device, nvmlPowerValue_v2_t *powerValue) = NULL;

static NTSTATUS wine_nvmlDeviceSetPowerManagementLimit_v2(void *args)
{
    struct nvmlDeviceSetPowerManagementLimit_v2_params *params = args;
    params->_result = (pnvmlDeviceSetPowerManagementLimit_v2
        ? pnvmlDeviceSetPowerManagementLimit_v2(params->device, params->powerValue)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetAccountingMode)(nvmlDevice_t device, nvmlEnableState_t *mode) = NULL;

static NTSTATUS wine_nvmlDeviceGetAccountingMode(void *args)
{
    struct nvmlDeviceGetAccountingMode_params *params = args;
    params->_result = (pnvmlDeviceGetAccountingMode
        ? pnvmlDeviceGetAccountingMode(params->device, params->mode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetAccountingStats)(nvmlDevice_t device, unsigned int pid, nvmlAccountingStats_t *stats) = NULL;

static NTSTATUS wine_nvmlDeviceGetAccountingStats(void *args)
{
    struct nvmlDeviceGetAccountingStats_params *params = args;
    params->_result = (pnvmlDeviceGetAccountingStats
        ? pnvmlDeviceGetAccountingStats(params->device, params->pid, params->stats)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetAccountingPids)(nvmlDevice_t device, unsigned int *count, unsigned int *pids) = NULL;

static NTSTATUS wine_nvmlDeviceGetAccountingPids(void *args)
{
    struct nvmlDeviceGetAccountingPids_params *params = args;
    params->_result = (pnvmlDeviceGetAccountingPids
        ? pnvmlDeviceGetAccountingPids(params->device, params->count, params->pids)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetAccountingBufferSize)(nvmlDevice_t device, unsigned int *bufferSize) = NULL;

static NTSTATUS wine_nvmlDeviceGetAccountingBufferSize(void *args)
{
    struct nvmlDeviceGetAccountingBufferSize_params *params = args;
    params->_result = (pnvmlDeviceGetAccountingBufferSize
        ? pnvmlDeviceGetAccountingBufferSize(params->device, params->bufferSize)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetRetiredPages)(nvmlDevice_t device, nvmlPageRetirementCause_t cause, unsigned int *pageCount, unsigned long long *addresses) = NULL;

static NTSTATUS wine_nvmlDeviceGetRetiredPages(void *args)
{
    struct nvmlDeviceGetRetiredPages_params *params = args;
    params->_result = (pnvmlDeviceGetRetiredPages
        ? pnvmlDeviceGetRetiredPages(params->device, params->cause, params->pageCount, params->addresses)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetRetiredPages_v2)(nvmlDevice_t device, nvmlPageRetirementCause_t cause, unsigned int *pageCount, unsigned long long *addresses, unsigned long long *timestamps) = NULL;

static NTSTATUS wine_nvmlDeviceGetRetiredPages_v2(void *args)
{
    struct nvmlDeviceGetRetiredPages_v2_params *params = args;
    params->_result = (pnvmlDeviceGetRetiredPages_v2
        ? pnvmlDeviceGetRetiredPages_v2(params->device, params->cause, params->pageCount, params->addresses, params->timestamps)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetRetiredPagesPendingStatus)(nvmlDevice_t device, nvmlEnableState_t *isPending) = NULL;

static NTSTATUS wine_nvmlDeviceGetRetiredPagesPendingStatus(void *args)
{
    struct nvmlDeviceGetRetiredPagesPendingStatus_params *params = args;
    params->_result = (pnvmlDeviceGetRetiredPagesPendingStatus
        ? pnvmlDeviceGetRetiredPagesPendingStatus(params->device, params->isPending)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetRemappedRows)(nvmlDevice_t device, unsigned int *corrRows, unsigned int *uncRows, unsigned int *isPending, unsigned int *failureOccurred) = NULL;

static NTSTATUS wine_nvmlDeviceGetRemappedRows(void *args)
{
    struct nvmlDeviceGetRemappedRows_params *params = args;
    params->_result = (pnvmlDeviceGetRemappedRows
        ? pnvmlDeviceGetRemappedRows(params->device, params->corrRows, params->uncRows, params->isPending, params->failureOccurred)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetRowRemapperHistogram)(nvmlDevice_t device, nvmlRowRemapperHistogramValues_t *values) = NULL;

static NTSTATUS wine_nvmlDeviceGetRowRemapperHistogram(void *args)
{
    struct nvmlDeviceGetRowRemapperHistogram_params *params = args;
    params->_result = (pnvmlDeviceGetRowRemapperHistogram
        ? pnvmlDeviceGetRowRemapperHistogram(params->device, params->values)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetArchitecture)(nvmlDevice_t device, nvmlDeviceArchitecture_t *arch) = NULL;

static NTSTATUS wine_nvmlDeviceGetArchitecture(void *args)
{
    struct nvmlDeviceGetArchitecture_params *params = args;
    params->_result = (pnvmlDeviceGetArchitecture
        ? pnvmlDeviceGetArchitecture(params->device, params->arch)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetProcessUtilization)(nvmlDevice_t device, nvmlProcessUtilizationSample_t *utilization, unsigned int *processSamplesCount, unsigned long long lastSeenTimeStamp) = NULL;

static NTSTATUS wine_nvmlDeviceGetProcessUtilization(void *args)
{
    struct nvmlDeviceGetProcessUtilization_params *params = args;
    params->_result = (pnvmlDeviceGetProcessUtilization
        ? pnvmlDeviceGetProcessUtilization(params->device, params->utilization, params->processSamplesCount, params->lastSeenTimeStamp)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetProcessesUtilizationInfo)(nvmlDevice_t device, nvmlProcessesUtilizationInfo_t *procesesUtilInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetProcessesUtilizationInfo(void *args)
{
    struct nvmlDeviceGetProcessesUtilizationInfo_params *params = args;
    params->_result = (pnvmlDeviceGetProcessesUtilizationInfo
        ? pnvmlDeviceGetProcessesUtilizationInfo(params->device, params->procesesUtilInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPlatformInfo)(nvmlDevice_t device, nvmlPlatformInfo_t *platformInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetPlatformInfo(void *args)
{
    struct nvmlDeviceGetPlatformInfo_params *params = args;
    params->_result = (pnvmlDeviceGetPlatformInfo
        ? pnvmlDeviceGetPlatformInfo(params->device, params->platformInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPdi)(nvmlDevice_t device, nvmlPdi_t *pdi) = NULL;

static NTSTATUS wine_nvmlDeviceGetPdi(void *args)
{
    struct nvmlDeviceGetPdi_params *params = args;
    params->_result = (pnvmlDeviceGetPdi
        ? pnvmlDeviceGetPdi(params->device, params->pdi)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceResetApplicationsClocks)(nvmlDevice_t device) = NULL;

static NTSTATUS wine_nvmlDeviceResetApplicationsClocks(void *args)
{
    struct nvmlDeviceResetApplicationsClocks_params *params = args;
    params->_result = (pnvmlDeviceResetApplicationsClocks
        ? pnvmlDeviceResetApplicationsClocks(params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetAutoBoostedClocksEnabled)(nvmlDevice_t device, nvmlEnableState_t enabled) = NULL;

static NTSTATUS wine_nvmlDeviceSetAutoBoostedClocksEnabled(void *args)
{
    struct nvmlDeviceSetAutoBoostedClocksEnabled_params *params = args;
    params->_result = (pnvmlDeviceSetAutoBoostedClocksEnabled
        ? pnvmlDeviceSetAutoBoostedClocksEnabled(params->device, params->enabled)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetDefaultFanSpeed_v2)(nvmlDevice_t device, unsigned int fan) = NULL;

static NTSTATUS wine_nvmlDeviceSetDefaultFanSpeed_v2(void *args)
{
    struct nvmlDeviceSetDefaultFanSpeed_v2_params *params = args;
    params->_result = (pnvmlDeviceSetDefaultFanSpeed_v2
        ? pnvmlDeviceSetDefaultFanSpeed_v2(params->device, params->fan)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetFanControlPolicy)(nvmlDevice_t device, unsigned int fan, nvmlFanControlPolicy_t policy) = NULL;

static NTSTATUS wine_nvmlDeviceSetFanControlPolicy(void *args)
{
    struct nvmlDeviceSetFanControlPolicy_params *params = args;
    params->_result = (pnvmlDeviceSetFanControlPolicy
        ? pnvmlDeviceSetFanControlPolicy(params->device, params->fan, params->policy)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetTemperatureThreshold)(nvmlDevice_t device, nvmlTemperatureThresholds_t thresholdType, int *temp) = NULL;

static NTSTATUS wine_nvmlDeviceSetTemperatureThreshold(void *args)
{
    struct nvmlDeviceSetTemperatureThreshold_params *params = args;
    params->_result = (pnvmlDeviceSetTemperatureThreshold
        ? pnvmlDeviceSetTemperatureThreshold(params->device, params->thresholdType, params->temp)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetFanSpeed_v2)(nvmlDevice_t device, unsigned int fan, unsigned int speed) = NULL;

static NTSTATUS wine_nvmlDeviceSetFanSpeed_v2(void *args)
{
    struct nvmlDeviceSetFanSpeed_v2_params *params = args;
    params->_result = (pnvmlDeviceSetFanSpeed_v2
        ? pnvmlDeviceSetFanSpeed_v2(params->device, params->fan, params->speed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetGpcClkVfOffset)(nvmlDevice_t device, int offset) = NULL;

static NTSTATUS wine_nvmlDeviceSetGpcClkVfOffset(void *args)
{
    struct nvmlDeviceSetGpcClkVfOffset_params *params = args;
    params->_result = (pnvmlDeviceSetGpcClkVfOffset
        ? pnvmlDeviceSetGpcClkVfOffset(params->device, params->offset)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetMemClkVfOffset)(nvmlDevice_t device, int offset) = NULL;

static NTSTATUS wine_nvmlDeviceSetMemClkVfOffset(void *args)
{
    struct nvmlDeviceSetMemClkVfOffset_params *params = args;
    params->_result = (pnvmlDeviceSetMemClkVfOffset
        ? pnvmlDeviceSetMemClkVfOffset(params->device, params->offset)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkState)(nvmlDevice_t device, unsigned int link, nvmlEnableState_t *isActive) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkState(void *args)
{
    struct nvmlDeviceGetNvLinkState_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkState
        ? pnvmlDeviceGetNvLinkState(params->device, params->link, params->isActive)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkVersion)(nvmlDevice_t device, unsigned int link, unsigned int *version) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkVersion(void *args)
{
    struct nvmlDeviceGetNvLinkVersion_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkVersion
        ? pnvmlDeviceGetNvLinkVersion(params->device, params->link, params->version)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkCapability)(nvmlDevice_t device, unsigned int link, nvmlNvLinkCapability_t capability, unsigned int *capResult) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkCapability(void *args)
{
    struct nvmlDeviceGetNvLinkCapability_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkCapability
        ? pnvmlDeviceGetNvLinkCapability(params->device, params->link, params->capability, params->capResult)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkRemotePciInfo_v2)(nvmlDevice_t device, unsigned int link, nvmlPciInfo_t *pci) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkRemotePciInfo_v2(void *args)
{
    struct nvmlDeviceGetNvLinkRemotePciInfo_v2_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkRemotePciInfo_v2
        ? pnvmlDeviceGetNvLinkRemotePciInfo_v2(params->device, params->link, params->pci)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkErrorCounter)(nvmlDevice_t device, unsigned int link, nvmlNvLinkErrorCounter_t counter, unsigned long long *counterValue) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkErrorCounter(void *args)
{
    struct nvmlDeviceGetNvLinkErrorCounter_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkErrorCounter
        ? pnvmlDeviceGetNvLinkErrorCounter(params->device, params->link, params->counter, params->counterValue)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceResetNvLinkErrorCounters)(nvmlDevice_t device, unsigned int link) = NULL;

static NTSTATUS wine_nvmlDeviceResetNvLinkErrorCounters(void *args)
{
    struct nvmlDeviceResetNvLinkErrorCounters_params *params = args;
    params->_result = (pnvmlDeviceResetNvLinkErrorCounters
        ? pnvmlDeviceResetNvLinkErrorCounters(params->device, params->link)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetNvLinkUtilizationControl)(nvmlDevice_t device, unsigned int link, unsigned int counter, nvmlNvLinkUtilizationControl_t *control, unsigned int reset) = NULL;

static NTSTATUS wine_nvmlDeviceSetNvLinkUtilizationControl(void *args)
{
    struct nvmlDeviceSetNvLinkUtilizationControl_params *params = args;
    params->_result = (pnvmlDeviceSetNvLinkUtilizationControl
        ? pnvmlDeviceSetNvLinkUtilizationControl(params->device, params->link, params->counter, params->control, params->reset)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkUtilizationControl)(nvmlDevice_t device, unsigned int link, unsigned int counter, nvmlNvLinkUtilizationControl_t *control) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkUtilizationControl(void *args)
{
    struct nvmlDeviceGetNvLinkUtilizationControl_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkUtilizationControl
        ? pnvmlDeviceGetNvLinkUtilizationControl(params->device, params->link, params->counter, params->control)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkUtilizationCounter)(nvmlDevice_t device, unsigned int link, unsigned int counter, unsigned long long *rxcounter, unsigned long long *txcounter) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkUtilizationCounter(void *args)
{
    struct nvmlDeviceGetNvLinkUtilizationCounter_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkUtilizationCounter
        ? pnvmlDeviceGetNvLinkUtilizationCounter(params->device, params->link, params->counter, params->rxcounter, params->txcounter)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceFreezeNvLinkUtilizationCounter)(nvmlDevice_t device, unsigned int link, unsigned int counter, nvmlEnableState_t freeze) = NULL;

static NTSTATUS wine_nvmlDeviceFreezeNvLinkUtilizationCounter(void *args)
{
    struct nvmlDeviceFreezeNvLinkUtilizationCounter_params *params = args;
    params->_result = (pnvmlDeviceFreezeNvLinkUtilizationCounter
        ? pnvmlDeviceFreezeNvLinkUtilizationCounter(params->device, params->link, params->counter, params->freeze)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceResetNvLinkUtilizationCounter)(nvmlDevice_t device, unsigned int link, unsigned int counter) = NULL;

static NTSTATUS wine_nvmlDeviceResetNvLinkUtilizationCounter(void *args)
{
    struct nvmlDeviceResetNvLinkUtilizationCounter_params *params = args;
    params->_result = (pnvmlDeviceResetNvLinkUtilizationCounter
        ? pnvmlDeviceResetNvLinkUtilizationCounter(params->device, params->link, params->counter)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkRemoteDeviceType)(nvmlDevice_t device, unsigned int link, nvmlIntNvLinkDeviceType_t *pNvLinkDeviceType) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkRemoteDeviceType(void *args)
{
    struct nvmlDeviceGetNvLinkRemoteDeviceType_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkRemoteDeviceType
        ? pnvmlDeviceGetNvLinkRemoteDeviceType(params->device, params->link, params->pNvLinkDeviceType)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetNvLinkDeviceLowPowerThreshold)(nvmlDevice_t device, nvmlNvLinkPowerThres_t *info) = NULL;

static NTSTATUS wine_nvmlDeviceSetNvLinkDeviceLowPowerThreshold(void *args)
{
    struct nvmlDeviceSetNvLinkDeviceLowPowerThreshold_params *params = args;
    params->_result = (pnvmlDeviceSetNvLinkDeviceLowPowerThreshold
        ? pnvmlDeviceSetNvLinkDeviceLowPowerThreshold(params->device, params->info)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemSetNvlinkBwMode)(unsigned int nvlinkBwMode) = NULL;

static NTSTATUS wine_nvmlSystemSetNvlinkBwMode(void *args)
{
    struct nvmlSystemSetNvlinkBwMode_params *params = args;
    params->_result = (pnvmlSystemSetNvlinkBwMode
        ? pnvmlSystemSetNvlinkBwMode(params->nvlinkBwMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemGetNvlinkBwMode)(unsigned int *nvlinkBwMode) = NULL;

static NTSTATUS wine_nvmlSystemGetNvlinkBwMode(void *args)
{
    struct nvmlSystemGetNvlinkBwMode_params *params = args;
    params->_result = (pnvmlSystemGetNvlinkBwMode
        ? pnvmlSystemGetNvlinkBwMode(params->nvlinkBwMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvlinkSupportedBwModes)(nvmlDevice_t device, nvmlNvlinkSupportedBwModes_t *supportedBwMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvlinkSupportedBwModes(void *args)
{
    struct nvmlDeviceGetNvlinkSupportedBwModes_params *params = args;
    params->_result = (pnvmlDeviceGetNvlinkSupportedBwModes
        ? pnvmlDeviceGetNvlinkSupportedBwModes(params->device, params->supportedBwMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvlinkBwMode)(nvmlDevice_t device, nvmlNvlinkGetBwMode_t *getBwMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvlinkBwMode(void *args)
{
    struct nvmlDeviceGetNvlinkBwMode_params *params = args;
    params->_result = (pnvmlDeviceGetNvlinkBwMode
        ? pnvmlDeviceGetNvlinkBwMode(params->device, params->getBwMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetNvlinkBwMode)(nvmlDevice_t device, nvmlNvlinkSetBwMode_t *setBwMode) = NULL;

static NTSTATUS wine_nvmlDeviceSetNvlinkBwMode(void *args)
{
    struct nvmlDeviceSetNvlinkBwMode_params *params = args;
    params->_result = (pnvmlDeviceSetNvlinkBwMode
        ? pnvmlDeviceSetNvlinkBwMode(params->device, params->setBwMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkInfo)(nvmlDevice_t device, nvmlNvLinkInfo_t *info) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkInfo(void *args)
{
    struct nvmlDeviceGetNvLinkInfo_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkInfo
        ? pnvmlDeviceGetNvLinkInfo(params->device, params->info)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlEventSetCreate)(nvmlEventSet_t *set) = NULL;

static NTSTATUS wine_nvmlEventSetCreate(void *args)
{
    struct nvmlEventSetCreate_params *params = args;
    params->_result = (pnvmlEventSetCreate
        ? pnvmlEventSetCreate(params->set)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlEventSetWait_v2)(nvmlEventSet_t set, nvmlEventData_t * data, unsigned int timeoutms) = NULL;

static NTSTATUS wine_nvmlEventSetWait_v2(void *args)
{
    struct nvmlEventSetWait_v2_params *params = args;
    params->_result = (pnvmlEventSetWait_v2
        ? pnvmlEventSetWait_v2(params->set, params->data, params->timeoutms)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlEventSetFree)(nvmlEventSet_t set) = NULL;

static NTSTATUS wine_nvmlEventSetFree(void *args)
{
    struct nvmlEventSetFree_params *params = args;
    params->_result = (pnvmlEventSetFree
        ? pnvmlEventSetFree(params->set)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemEventSetCreate)(nvmlSystemEventSetCreateRequest_t *request) = NULL;

static NTSTATUS wine_nvmlSystemEventSetCreate(void *args)
{
    struct nvmlSystemEventSetCreate_params *params = args;
    params->_result = (pnvmlSystemEventSetCreate
        ? pnvmlSystemEventSetCreate(params->request)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemEventSetFree)(nvmlSystemEventSetFreeRequest_t *request) = NULL;

static NTSTATUS wine_nvmlSystemEventSetFree(void *args)
{
    struct nvmlSystemEventSetFree_params *params = args;
    params->_result = (pnvmlSystemEventSetFree
        ? pnvmlSystemEventSetFree(params->request)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemRegisterEvents)(nvmlSystemRegisterEventRequest_t *request) = NULL;

static NTSTATUS wine_nvmlSystemRegisterEvents(void *args)
{
    struct nvmlSystemRegisterEvents_params *params = args;
    params->_result = (pnvmlSystemRegisterEvents
        ? pnvmlSystemRegisterEvents(params->request)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSystemEventSetWait)(nvmlSystemEventSetWaitRequest_t *request) = NULL;

static NTSTATUS wine_nvmlSystemEventSetWait(void *args)
{
    struct nvmlSystemEventSetWait_params *params = args;
    params->_result = (pnvmlSystemEventSetWait
        ? pnvmlSystemEventSetWait(params->request)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetFieldValues)(nvmlDevice_t device, int valuesCount, nvmlFieldValue_t *values) = NULL;

static NTSTATUS wine_nvmlDeviceGetFieldValues(void *args)
{
    struct nvmlDeviceGetFieldValues_params *params = args;
    params->_result = (pnvmlDeviceGetFieldValues
        ? pnvmlDeviceGetFieldValues(params->device, params->valuesCount, params->values)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceClearFieldValues)(nvmlDevice_t device, int valuesCount, nvmlFieldValue_t *values) = NULL;

static NTSTATUS wine_nvmlDeviceClearFieldValues(void *args)
{
    struct nvmlDeviceClearFieldValues_params *params = args;
    params->_result = (pnvmlDeviceClearFieldValues
        ? pnvmlDeviceClearFieldValues(params->device, params->valuesCount, params->values)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVirtualizationMode)(nvmlDevice_t device, nvmlGpuVirtualizationMode_t *pVirtualMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetVirtualizationMode(void *args)
{
    struct nvmlDeviceGetVirtualizationMode_params *params = args;
    params->_result = (pnvmlDeviceGetVirtualizationMode
        ? pnvmlDeviceGetVirtualizationMode(params->device, params->pVirtualMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetHostVgpuMode)(nvmlDevice_t device, nvmlHostVgpuMode_t *pHostVgpuMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetHostVgpuMode(void *args)
{
    struct nvmlDeviceGetHostVgpuMode_params *params = args;
    params->_result = (pnvmlDeviceGetHostVgpuMode
        ? pnvmlDeviceGetHostVgpuMode(params->device, params->pHostVgpuMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetVirtualizationMode)(nvmlDevice_t device, nvmlGpuVirtualizationMode_t virtualMode) = NULL;

static NTSTATUS wine_nvmlDeviceSetVirtualizationMode(void *args)
{
    struct nvmlDeviceSetVirtualizationMode_params *params = args;
    params->_result = (pnvmlDeviceSetVirtualizationMode
        ? pnvmlDeviceSetVirtualizationMode(params->device, params->virtualMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuHeterogeneousMode)(nvmlDevice_t device, nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuHeterogeneousMode(void *args)
{
    struct nvmlDeviceGetVgpuHeterogeneousMode_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuHeterogeneousMode
        ? pnvmlDeviceGetVgpuHeterogeneousMode(params->device, params->pHeterogeneousMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetVgpuHeterogeneousMode)(nvmlDevice_t device, const nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode) = NULL;

static NTSTATUS wine_nvmlDeviceSetVgpuHeterogeneousMode(void *args)
{
    struct nvmlDeviceSetVgpuHeterogeneousMode_params *params = args;
    params->_result = (pnvmlDeviceSetVgpuHeterogeneousMode
        ? pnvmlDeviceSetVgpuHeterogeneousMode(params->device, params->pHeterogeneousMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetPlacementId)(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuPlacementId_t *pPlacement) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetPlacementId(void *args)
{
    struct nvmlVgpuInstanceGetPlacementId_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetPlacementId
        ? pnvmlVgpuInstanceGetPlacementId(params->vgpuInstance, params->pPlacement)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuTypeSupportedPlacements)(nvmlDevice_t device, nvmlVgpuTypeId_t vgpuTypeId, nvmlVgpuPlacementList_t *pPlacementList) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuTypeSupportedPlacements(void *args)
{
    struct nvmlDeviceGetVgpuTypeSupportedPlacements_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuTypeSupportedPlacements
        ? pnvmlDeviceGetVgpuTypeSupportedPlacements(params->device, params->vgpuTypeId, params->pPlacementList)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuTypeCreatablePlacements)(nvmlDevice_t device, nvmlVgpuTypeId_t vgpuTypeId, nvmlVgpuPlacementList_t *pPlacementList) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuTypeCreatablePlacements(void *args)
{
    struct nvmlDeviceGetVgpuTypeCreatablePlacements_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuTypeCreatablePlacements
        ? pnvmlDeviceGetVgpuTypeCreatablePlacements(params->device, params->vgpuTypeId, params->pPlacementList)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetGspHeapSize)(nvmlVgpuTypeId_t vgpuTypeId, unsigned long long *gspHeapSize) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetGspHeapSize(void *args)
{
    struct nvmlVgpuTypeGetGspHeapSize_params *params = args;
    params->_result = (pnvmlVgpuTypeGetGspHeapSize
        ? pnvmlVgpuTypeGetGspHeapSize(params->vgpuTypeId, params->gspHeapSize)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetFbReservation)(nvmlVgpuTypeId_t vgpuTypeId, unsigned long long *fbReservation) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetFbReservation(void *args)
{
    struct nvmlVgpuTypeGetFbReservation_params *params = args;
    params->_result = (pnvmlVgpuTypeGetFbReservation
        ? pnvmlVgpuTypeGetFbReservation(params->vgpuTypeId, params->fbReservation)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetRuntimeStateSize)(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuRuntimeState_t *pState) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetRuntimeStateSize(void *args)
{
    struct nvmlVgpuInstanceGetRuntimeStateSize_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetRuntimeStateSize
        ? pnvmlVgpuInstanceGetRuntimeStateSize(params->vgpuInstance, params->pState)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetVgpuCapabilities)(nvmlDevice_t device, nvmlDeviceVgpuCapability_t capability, nvmlEnableState_t state) = NULL;

static NTSTATUS wine_nvmlDeviceSetVgpuCapabilities(void *args)
{
    struct nvmlDeviceSetVgpuCapabilities_params *params = args;
    params->_result = (pnvmlDeviceSetVgpuCapabilities
        ? pnvmlDeviceSetVgpuCapabilities(params->device, params->capability, params->state)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGridLicensableFeatures_v4)(nvmlDevice_t device, nvmlGridLicensableFeatures_t *pGridLicensableFeatures) = NULL;

static NTSTATUS wine_nvmlDeviceGetGridLicensableFeatures_v4(void *args)
{
    struct nvmlDeviceGetGridLicensableFeatures_v4_params *params = args;
    params->_result = (pnvmlDeviceGetGridLicensableFeatures_v4
        ? pnvmlDeviceGetGridLicensableFeatures_v4(params->device, params->pGridLicensableFeatures)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGetVgpuDriverCapabilities)(nvmlVgpuDriverCapability_t capability, unsigned int *capResult) = NULL;

static NTSTATUS wine_nvmlGetVgpuDriverCapabilities(void *args)
{
    struct nvmlGetVgpuDriverCapabilities_params *params = args;
    params->_result = (pnvmlGetVgpuDriverCapabilities
        ? pnvmlGetVgpuDriverCapabilities(params->capability, params->capResult)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuCapabilities)(nvmlDevice_t device, nvmlDeviceVgpuCapability_t capability, unsigned int *capResult) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuCapabilities(void *args)
{
    struct nvmlDeviceGetVgpuCapabilities_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuCapabilities
        ? pnvmlDeviceGetVgpuCapabilities(params->device, params->capability, params->capResult)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSupportedVgpus)(nvmlDevice_t device, unsigned int *vgpuCount, nvmlVgpuTypeId_t *vgpuTypeIds) = NULL;

static NTSTATUS wine_nvmlDeviceGetSupportedVgpus(void *args)
{
    struct nvmlDeviceGetSupportedVgpus_params *params = args;
    params->_result = (pnvmlDeviceGetSupportedVgpus
        ? pnvmlDeviceGetSupportedVgpus(params->device, params->vgpuCount, params->vgpuTypeIds)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCreatableVgpus)(nvmlDevice_t device, unsigned int *vgpuCount, nvmlVgpuTypeId_t *vgpuTypeIds) = NULL;

static NTSTATUS wine_nvmlDeviceGetCreatableVgpus(void *args)
{
    struct nvmlDeviceGetCreatableVgpus_params *params = args;
    params->_result = (pnvmlDeviceGetCreatableVgpus
        ? pnvmlDeviceGetCreatableVgpus(params->device, params->vgpuCount, params->vgpuTypeIds)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetClass)(nvmlVgpuTypeId_t vgpuTypeId, char *vgpuTypeClass, unsigned int *size) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetClass(void *args)
{
    struct nvmlVgpuTypeGetClass_params *params = args;
    params->_result = (pnvmlVgpuTypeGetClass
        ? pnvmlVgpuTypeGetClass(params->vgpuTypeId, params->vgpuTypeClass, params->size)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetName)(nvmlVgpuTypeId_t vgpuTypeId, char *vgpuTypeName, unsigned int *size) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetName(void *args)
{
    struct nvmlVgpuTypeGetName_params *params = args;
    params->_result = (pnvmlVgpuTypeGetName
        ? pnvmlVgpuTypeGetName(params->vgpuTypeId, params->vgpuTypeName, params->size)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetGpuInstanceProfileId)(nvmlVgpuTypeId_t vgpuTypeId, unsigned int *gpuInstanceProfileId) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetGpuInstanceProfileId(void *args)
{
    struct nvmlVgpuTypeGetGpuInstanceProfileId_params *params = args;
    params->_result = (pnvmlVgpuTypeGetGpuInstanceProfileId
        ? pnvmlVgpuTypeGetGpuInstanceProfileId(params->vgpuTypeId, params->gpuInstanceProfileId)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetDeviceID)(nvmlVgpuTypeId_t vgpuTypeId, unsigned long long *deviceID, unsigned long long *subsystemID) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetDeviceID(void *args)
{
    struct nvmlVgpuTypeGetDeviceID_params *params = args;
    params->_result = (pnvmlVgpuTypeGetDeviceID
        ? pnvmlVgpuTypeGetDeviceID(params->vgpuTypeId, params->deviceID, params->subsystemID)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetFramebufferSize)(nvmlVgpuTypeId_t vgpuTypeId, unsigned long long *fbSize) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetFramebufferSize(void *args)
{
    struct nvmlVgpuTypeGetFramebufferSize_params *params = args;
    params->_result = (pnvmlVgpuTypeGetFramebufferSize
        ? pnvmlVgpuTypeGetFramebufferSize(params->vgpuTypeId, params->fbSize)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetNumDisplayHeads)(nvmlVgpuTypeId_t vgpuTypeId, unsigned int *numDisplayHeads) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetNumDisplayHeads(void *args)
{
    struct nvmlVgpuTypeGetNumDisplayHeads_params *params = args;
    params->_result = (pnvmlVgpuTypeGetNumDisplayHeads
        ? pnvmlVgpuTypeGetNumDisplayHeads(params->vgpuTypeId, params->numDisplayHeads)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetResolution)(nvmlVgpuTypeId_t vgpuTypeId, unsigned int displayIndex, unsigned int *xdim, unsigned int *ydim) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetResolution(void *args)
{
    struct nvmlVgpuTypeGetResolution_params *params = args;
    params->_result = (pnvmlVgpuTypeGetResolution
        ? pnvmlVgpuTypeGetResolution(params->vgpuTypeId, params->displayIndex, params->xdim, params->ydim)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetLicense)(nvmlVgpuTypeId_t vgpuTypeId, char *vgpuTypeLicenseString, unsigned int size) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetLicense(void *args)
{
    struct nvmlVgpuTypeGetLicense_params *params = args;
    params->_result = (pnvmlVgpuTypeGetLicense
        ? pnvmlVgpuTypeGetLicense(params->vgpuTypeId, params->vgpuTypeLicenseString, params->size)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetFrameRateLimit)(nvmlVgpuTypeId_t vgpuTypeId, unsigned int *frameRateLimit) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetFrameRateLimit(void *args)
{
    struct nvmlVgpuTypeGetFrameRateLimit_params *params = args;
    params->_result = (pnvmlVgpuTypeGetFrameRateLimit
        ? pnvmlVgpuTypeGetFrameRateLimit(params->vgpuTypeId, params->frameRateLimit)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetMaxInstances)(nvmlDevice_t device, nvmlVgpuTypeId_t vgpuTypeId, unsigned int *vgpuInstanceCount) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetMaxInstances(void *args)
{
    struct nvmlVgpuTypeGetMaxInstances_params *params = args;
    params->_result = (pnvmlVgpuTypeGetMaxInstances
        ? pnvmlVgpuTypeGetMaxInstances(params->device, params->vgpuTypeId, params->vgpuInstanceCount)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetMaxInstancesPerVm)(nvmlVgpuTypeId_t vgpuTypeId, unsigned int *vgpuInstanceCountPerVm) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetMaxInstancesPerVm(void *args)
{
    struct nvmlVgpuTypeGetMaxInstancesPerVm_params *params = args;
    params->_result = (pnvmlVgpuTypeGetMaxInstancesPerVm
        ? pnvmlVgpuTypeGetMaxInstancesPerVm(params->vgpuTypeId, params->vgpuInstanceCountPerVm)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetBAR1Info)(nvmlVgpuTypeId_t vgpuTypeId, nvmlVgpuTypeBar1Info_t *bar1Info) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetBAR1Info(void *args)
{
    struct nvmlVgpuTypeGetBAR1Info_params *params = args;
    params->_result = (pnvmlVgpuTypeGetBAR1Info
        ? pnvmlVgpuTypeGetBAR1Info(params->vgpuTypeId, params->bar1Info)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetActiveVgpus)(nvmlDevice_t device, unsigned int *vgpuCount, nvmlVgpuInstance_t *vgpuInstances) = NULL;

static NTSTATUS wine_nvmlDeviceGetActiveVgpus(void *args)
{
    struct nvmlDeviceGetActiveVgpus_params *params = args;
    params->_result = (pnvmlDeviceGetActiveVgpus
        ? pnvmlDeviceGetActiveVgpus(params->device, params->vgpuCount, params->vgpuInstances)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetVmID)(nvmlVgpuInstance_t vgpuInstance, char *vmId, unsigned int size, nvmlVgpuVmIdType_t *vmIdType) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetVmID(void *args)
{
    struct nvmlVgpuInstanceGetVmID_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetVmID
        ? pnvmlVgpuInstanceGetVmID(params->vgpuInstance, params->vmId, params->size, params->vmIdType)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetUUID)(nvmlVgpuInstance_t vgpuInstance, char *uuid, unsigned int size) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetUUID(void *args)
{
    struct nvmlVgpuInstanceGetUUID_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetUUID
        ? pnvmlVgpuInstanceGetUUID(params->vgpuInstance, params->uuid, params->size)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetVmDriverVersion)(nvmlVgpuInstance_t vgpuInstance, char* version, unsigned int length) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetVmDriverVersion(void *args)
{
    struct nvmlVgpuInstanceGetVmDriverVersion_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetVmDriverVersion
        ? pnvmlVgpuInstanceGetVmDriverVersion(params->vgpuInstance, params->version, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetFbUsage)(nvmlVgpuInstance_t vgpuInstance, unsigned long long *fbUsage) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetFbUsage(void *args)
{
    struct nvmlVgpuInstanceGetFbUsage_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetFbUsage
        ? pnvmlVgpuInstanceGetFbUsage(params->vgpuInstance, params->fbUsage)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetLicenseStatus)(nvmlVgpuInstance_t vgpuInstance, unsigned int *licensed) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetLicenseStatus(void *args)
{
    struct nvmlVgpuInstanceGetLicenseStatus_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetLicenseStatus
        ? pnvmlVgpuInstanceGetLicenseStatus(params->vgpuInstance, params->licensed)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetType)(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuTypeId_t *vgpuTypeId) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetType(void *args)
{
    struct nvmlVgpuInstanceGetType_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetType
        ? pnvmlVgpuInstanceGetType(params->vgpuInstance, params->vgpuTypeId)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetFrameRateLimit)(nvmlVgpuInstance_t vgpuInstance, unsigned int *frameRateLimit) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetFrameRateLimit(void *args)
{
    struct nvmlVgpuInstanceGetFrameRateLimit_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetFrameRateLimit
        ? pnvmlVgpuInstanceGetFrameRateLimit(params->vgpuInstance, params->frameRateLimit)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetEccMode)(nvmlVgpuInstance_t vgpuInstance, nvmlEnableState_t *eccMode) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetEccMode(void *args)
{
    struct nvmlVgpuInstanceGetEccMode_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetEccMode
        ? pnvmlVgpuInstanceGetEccMode(params->vgpuInstance, params->eccMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetEncoderCapacity)(nvmlVgpuInstance_t vgpuInstance, unsigned int *encoderCapacity) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetEncoderCapacity(void *args)
{
    struct nvmlVgpuInstanceGetEncoderCapacity_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetEncoderCapacity
        ? pnvmlVgpuInstanceGetEncoderCapacity(params->vgpuInstance, params->encoderCapacity)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceSetEncoderCapacity)(nvmlVgpuInstance_t vgpuInstance, unsigned int encoderCapacity) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceSetEncoderCapacity(void *args)
{
    struct nvmlVgpuInstanceSetEncoderCapacity_params *params = args;
    params->_result = (pnvmlVgpuInstanceSetEncoderCapacity
        ? pnvmlVgpuInstanceSetEncoderCapacity(params->vgpuInstance, params->encoderCapacity)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetEncoderStats)(nvmlVgpuInstance_t vgpuInstance, unsigned int *sessionCount, unsigned int *averageFps, unsigned int *averageLatency) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetEncoderStats(void *args)
{
    struct nvmlVgpuInstanceGetEncoderStats_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetEncoderStats
        ? pnvmlVgpuInstanceGetEncoderStats(params->vgpuInstance, params->sessionCount, params->averageFps, params->averageLatency)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetEncoderSessions)(nvmlVgpuInstance_t vgpuInstance, unsigned int *sessionCount, nvmlEncoderSessionInfo_t *sessionInfo) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetEncoderSessions(void *args)
{
    struct nvmlVgpuInstanceGetEncoderSessions_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetEncoderSessions
        ? pnvmlVgpuInstanceGetEncoderSessions(params->vgpuInstance, params->sessionCount, params->sessionInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetFBCStats)(nvmlVgpuInstance_t vgpuInstance, nvmlFBCStats_t *fbcStats) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetFBCStats(void *args)
{
    struct nvmlVgpuInstanceGetFBCStats_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetFBCStats
        ? pnvmlVgpuInstanceGetFBCStats(params->vgpuInstance, params->fbcStats)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetFBCSessions)(nvmlVgpuInstance_t vgpuInstance, unsigned int *sessionCount, nvmlFBCSessionInfo_t *sessionInfo) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetFBCSessions(void *args)
{
    struct nvmlVgpuInstanceGetFBCSessions_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetFBCSessions
        ? pnvmlVgpuInstanceGetFBCSessions(params->vgpuInstance, params->sessionCount, params->sessionInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetGpuInstanceId)(nvmlVgpuInstance_t vgpuInstance, unsigned int *gpuInstanceId) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetGpuInstanceId(void *args)
{
    struct nvmlVgpuInstanceGetGpuInstanceId_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetGpuInstanceId
        ? pnvmlVgpuInstanceGetGpuInstanceId(params->vgpuInstance, params->gpuInstanceId)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetGpuPciId)(nvmlVgpuInstance_t vgpuInstance, char *vgpuPciId, unsigned int *length) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetGpuPciId(void *args)
{
    struct nvmlVgpuInstanceGetGpuPciId_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetGpuPciId
        ? pnvmlVgpuInstanceGetGpuPciId(params->vgpuInstance, params->vgpuPciId, params->length)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetCapabilities)(nvmlVgpuTypeId_t vgpuTypeId, nvmlVgpuCapability_t capability, unsigned int *capResult) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetCapabilities(void *args)
{
    struct nvmlVgpuTypeGetCapabilities_params *params = args;
    params->_result = (pnvmlVgpuTypeGetCapabilities
        ? pnvmlVgpuTypeGetCapabilities(params->vgpuTypeId, params->capability, params->capResult)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetMdevUUID)(nvmlVgpuInstance_t vgpuInstance, char *mdevUuid, unsigned int size) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetMdevUUID(void *args)
{
    struct nvmlVgpuInstanceGetMdevUUID_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetMdevUUID
        ? pnvmlVgpuInstanceGetMdevUUID(params->vgpuInstance, params->mdevUuid, params->size)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpuInstanceGetCreatableVgpus)(nvmlGpuInstance_t gpuInstance, nvmlVgpuTypeIdInfo_t *pVgpus) = NULL;

static NTSTATUS wine_nvmlGpuInstanceGetCreatableVgpus(void *args)
{
    struct nvmlGpuInstanceGetCreatableVgpus_params *params = args;
    params->_result = (pnvmlGpuInstanceGetCreatableVgpus
        ? pnvmlGpuInstanceGetCreatableVgpus(params->gpuInstance, params->pVgpus)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuTypeGetMaxInstancesPerGpuInstance)(nvmlVgpuTypeMaxInstance_t *pMaxInstance) = NULL;

static NTSTATUS wine_nvmlVgpuTypeGetMaxInstancesPerGpuInstance(void *args)
{
    struct nvmlVgpuTypeGetMaxInstancesPerGpuInstance_params *params = args;
    params->_result = (pnvmlVgpuTypeGetMaxInstancesPerGpuInstance
        ? pnvmlVgpuTypeGetMaxInstancesPerGpuInstance(params->pMaxInstance)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpuInstanceGetActiveVgpus)(nvmlGpuInstance_t gpuInstance, nvmlActiveVgpuInstanceInfo_t *pVgpuInstanceInfo) = NULL;

static NTSTATUS wine_nvmlGpuInstanceGetActiveVgpus(void *args)
{
    struct nvmlGpuInstanceGetActiveVgpus_params *params = args;
    params->_result = (pnvmlGpuInstanceGetActiveVgpus
        ? pnvmlGpuInstanceGetActiveVgpus(params->gpuInstance, params->pVgpuInstanceInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpuInstanceSetVgpuSchedulerState)(nvmlGpuInstance_t gpuInstance, nvmlVgpuSchedulerState_t *pScheduler) = NULL;

static NTSTATUS wine_nvmlGpuInstanceSetVgpuSchedulerState(void *args)
{
    struct nvmlGpuInstanceSetVgpuSchedulerState_params *params = args;
    params->_result = (pnvmlGpuInstanceSetVgpuSchedulerState
        ? pnvmlGpuInstanceSetVgpuSchedulerState(params->gpuInstance, params->pScheduler)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpuInstanceGetVgpuSchedulerState)(nvmlGpuInstance_t gpuInstance, nvmlVgpuSchedulerStateInfo_t *pSchedulerStateInfo) = NULL;

static NTSTATUS wine_nvmlGpuInstanceGetVgpuSchedulerState(void *args)
{
    struct nvmlGpuInstanceGetVgpuSchedulerState_params *params = args;
    params->_result = (pnvmlGpuInstanceGetVgpuSchedulerState
        ? pnvmlGpuInstanceGetVgpuSchedulerState(params->gpuInstance, params->pSchedulerStateInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpuInstanceGetVgpuSchedulerLog)(nvmlGpuInstance_t gpuInstance, nvmlVgpuSchedulerLogInfo_t *pSchedulerLogInfo) = NULL;

static NTSTATUS wine_nvmlGpuInstanceGetVgpuSchedulerLog(void *args)
{
    struct nvmlGpuInstanceGetVgpuSchedulerLog_params *params = args;
    params->_result = (pnvmlGpuInstanceGetVgpuSchedulerLog
        ? pnvmlGpuInstanceGetVgpuSchedulerLog(params->gpuInstance, params->pSchedulerLogInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpuInstanceGetVgpuTypeCreatablePlacements)(nvmlGpuInstance_t gpuInstance, nvmlVgpuCreatablePlacementInfo_t *pCreatablePlacementInfo) = NULL;

static NTSTATUS wine_nvmlGpuInstanceGetVgpuTypeCreatablePlacements(void *args)
{
    struct nvmlGpuInstanceGetVgpuTypeCreatablePlacements_params *params = args;
    params->_result = (pnvmlGpuInstanceGetVgpuTypeCreatablePlacements
        ? pnvmlGpuInstanceGetVgpuTypeCreatablePlacements(params->gpuInstance, params->pCreatablePlacementInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpuInstanceGetVgpuHeterogeneousMode)(nvmlGpuInstance_t gpuInstance, nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode) = NULL;

static NTSTATUS wine_nvmlGpuInstanceGetVgpuHeterogeneousMode(void *args)
{
    struct nvmlGpuInstanceGetVgpuHeterogeneousMode_params *params = args;
    params->_result = (pnvmlGpuInstanceGetVgpuHeterogeneousMode
        ? pnvmlGpuInstanceGetVgpuHeterogeneousMode(params->gpuInstance, params->pHeterogeneousMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpuInstanceSetVgpuHeterogeneousMode)(nvmlGpuInstance_t gpuInstance, const nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode) = NULL;

static NTSTATUS wine_nvmlGpuInstanceSetVgpuHeterogeneousMode(void *args)
{
    struct nvmlGpuInstanceSetVgpuHeterogeneousMode_params *params = args;
    params->_result = (pnvmlGpuInstanceSetVgpuHeterogeneousMode
        ? pnvmlGpuInstanceSetVgpuHeterogeneousMode(params->gpuInstance, params->pHeterogeneousMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetMetadata)(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuMetadata_t *vgpuMetadata, unsigned int *bufferSize) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetMetadata(void *args)
{
    struct nvmlVgpuInstanceGetMetadata_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetMetadata
        ? pnvmlVgpuInstanceGetMetadata(params->vgpuInstance, params->vgpuMetadata, params->bufferSize)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuMetadata)(nvmlDevice_t device, nvmlVgpuPgpuMetadata_t *pgpuMetadata, unsigned int *bufferSize) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuMetadata(void *args)
{
    struct nvmlDeviceGetVgpuMetadata_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuMetadata
        ? pnvmlDeviceGetVgpuMetadata(params->device, params->pgpuMetadata, params->bufferSize)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGetVgpuCompatibility)(nvmlVgpuMetadata_t *vgpuMetadata, nvmlVgpuPgpuMetadata_t *pgpuMetadata, nvmlVgpuPgpuCompatibility_t *compatibilityInfo) = NULL;

static NTSTATUS wine_nvmlGetVgpuCompatibility(void *args)
{
    struct nvmlGetVgpuCompatibility_params *params = args;
    params->_result = (pnvmlGetVgpuCompatibility
        ? pnvmlGetVgpuCompatibility(params->vgpuMetadata, params->pgpuMetadata, params->compatibilityInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPgpuMetadataString)(nvmlDevice_t device, char *pgpuMetadata, unsigned int *bufferSize) = NULL;

static NTSTATUS wine_nvmlDeviceGetPgpuMetadataString(void *args)
{
    struct nvmlDeviceGetPgpuMetadataString_params *params = args;
    params->_result = (pnvmlDeviceGetPgpuMetadataString
        ? pnvmlDeviceGetPgpuMetadataString(params->device, params->pgpuMetadata, params->bufferSize)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuSchedulerLog)(nvmlDevice_t device, nvmlVgpuSchedulerLog_t *pSchedulerLog) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuSchedulerLog(void *args)
{
    struct nvmlDeviceGetVgpuSchedulerLog_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuSchedulerLog
        ? pnvmlDeviceGetVgpuSchedulerLog(params->device, params->pSchedulerLog)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuSchedulerState)(nvmlDevice_t device, nvmlVgpuSchedulerGetState_t *pSchedulerState) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuSchedulerState(void *args)
{
    struct nvmlDeviceGetVgpuSchedulerState_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuSchedulerState
        ? pnvmlDeviceGetVgpuSchedulerState(params->device, params->pSchedulerState)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuSchedulerCapabilities)(nvmlDevice_t device, nvmlVgpuSchedulerCapabilities_t *pCapabilities) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuSchedulerCapabilities(void *args)
{
    struct nvmlDeviceGetVgpuSchedulerCapabilities_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuSchedulerCapabilities
        ? pnvmlDeviceGetVgpuSchedulerCapabilities(params->device, params->pCapabilities)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceSetVgpuSchedulerState)(nvmlDevice_t device, nvmlVgpuSchedulerSetState_t *pSchedulerState) = NULL;

static NTSTATUS wine_nvmlDeviceSetVgpuSchedulerState(void *args)
{
    struct nvmlDeviceSetVgpuSchedulerState_params *params = args;
    params->_result = (pnvmlDeviceSetVgpuSchedulerState
        ? pnvmlDeviceSetVgpuSchedulerState(params->device, params->pSchedulerState)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGetVgpuVersion)(nvmlVgpuVersion_t *supported, nvmlVgpuVersion_t *current) = NULL;

static NTSTATUS wine_nvmlGetVgpuVersion(void *args)
{
    struct nvmlGetVgpuVersion_params *params = args;
    params->_result = (pnvmlGetVgpuVersion
        ? pnvmlGetVgpuVersion(params->supported, params->current)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlSetVgpuVersion)(nvmlVgpuVersion_t *vgpuVersion) = NULL;

static NTSTATUS wine_nvmlSetVgpuVersion(void *args)
{
    struct nvmlSetVgpuVersion_params *params = args;
    params->_result = (pnvmlSetVgpuVersion
        ? pnvmlSetVgpuVersion(params->vgpuVersion)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuUtilization)(nvmlDevice_t device, unsigned long long lastSeenTimeStamp, nvmlValueType_t *sampleValType, unsigned int *vgpuInstanceSamplesCount, nvmlVgpuInstanceUtilizationSample_t *utilizationSamples) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuUtilization(void *args)
{
    struct nvmlDeviceGetVgpuUtilization_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuUtilization
        ? pnvmlDeviceGetVgpuUtilization(params->device, params->lastSeenTimeStamp, params->sampleValType, params->vgpuInstanceSamplesCount, params->utilizationSamples)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuInstancesUtilizationInfo)(nvmlDevice_t device, nvmlVgpuInstancesUtilizationInfo_t *vgpuUtilInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuInstancesUtilizationInfo(void *args)
{
    struct nvmlDeviceGetVgpuInstancesUtilizationInfo_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuInstancesUtilizationInfo
        ? pnvmlDeviceGetVgpuInstancesUtilizationInfo(params->device, params->vgpuUtilInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuProcessUtilization)(nvmlDevice_t device, unsigned long long lastSeenTimeStamp, unsigned int *vgpuProcessSamplesCount, nvmlVgpuProcessUtilizationSample_t *utilizationSamples) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuProcessUtilization(void *args)
{
    struct nvmlDeviceGetVgpuProcessUtilization_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuProcessUtilization
        ? pnvmlDeviceGetVgpuProcessUtilization(params->device, params->lastSeenTimeStamp, params->vgpuProcessSamplesCount, params->utilizationSamples)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetVgpuProcessesUtilizationInfo)(nvmlDevice_t device, nvmlVgpuProcessesUtilizationInfo_t *vgpuProcUtilInfo) = NULL;

static NTSTATUS wine_nvmlDeviceGetVgpuProcessesUtilizationInfo(void *args)
{
    struct nvmlDeviceGetVgpuProcessesUtilizationInfo_params *params = args;
    params->_result = (pnvmlDeviceGetVgpuProcessesUtilizationInfo
        ? pnvmlDeviceGetVgpuProcessesUtilizationInfo(params->device, params->vgpuProcUtilInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetAccountingMode)(nvmlVgpuInstance_t vgpuInstance, nvmlEnableState_t *mode) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetAccountingMode(void *args)
{
    struct nvmlVgpuInstanceGetAccountingMode_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetAccountingMode
        ? pnvmlVgpuInstanceGetAccountingMode(params->vgpuInstance, params->mode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetAccountingPids)(nvmlVgpuInstance_t vgpuInstance, unsigned int *count, unsigned int *pids) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetAccountingPids(void *args)
{
    struct nvmlVgpuInstanceGetAccountingPids_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetAccountingPids
        ? pnvmlVgpuInstanceGetAccountingPids(params->vgpuInstance, params->count, params->pids)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetAccountingStats)(nvmlVgpuInstance_t vgpuInstance, unsigned int pid, nvmlAccountingStats_t *stats) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetAccountingStats(void *args)
{
    struct nvmlVgpuInstanceGetAccountingStats_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetAccountingStats
        ? pnvmlVgpuInstanceGetAccountingStats(params->vgpuInstance, params->pid, params->stats)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceClearAccountingPids)(nvmlVgpuInstance_t vgpuInstance) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceClearAccountingPids(void *args)
{
    struct nvmlVgpuInstanceClearAccountingPids_params *params = args;
    params->_result = (pnvmlVgpuInstanceClearAccountingPids
        ? pnvmlVgpuInstanceClearAccountingPids(params->vgpuInstance)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetLicenseInfo_v2)(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuLicenseInfo_t *licenseInfo) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetLicenseInfo_v2(void *args)
{
    struct nvmlVgpuInstanceGetLicenseInfo_v2_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetLicenseInfo_v2
        ? pnvmlVgpuInstanceGetLicenseInfo_v2(params->vgpuInstance, params->licenseInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGetExcludedDeviceCount)(unsigned int *deviceCount) = NULL;

static NTSTATUS wine_nvmlGetExcludedDeviceCount(void *args)
{
    struct nvmlGetExcludedDeviceCount_params *params = args;
    params->_result = (pnvmlGetExcludedDeviceCount
        ? pnvmlGetExcludedDeviceCount(params->deviceCount)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGetExcludedDeviceInfoByIndex)(unsigned int index, nvmlExcludedDeviceInfo_t *info) = NULL;

static NTSTATUS wine_nvmlGetExcludedDeviceInfoByIndex(void *args)
{
    struct nvmlGetExcludedDeviceInfoByIndex_params *params = args;
    params->_result = (pnvmlGetExcludedDeviceInfoByIndex
        ? pnvmlGetExcludedDeviceInfoByIndex(params->index, params->info)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMigMode)(nvmlDevice_t device, unsigned int *currentMode, unsigned int *pendingMode) = NULL;

static NTSTATUS wine_nvmlDeviceGetMigMode(void *args)
{
    struct nvmlDeviceGetMigMode_params *params = args;
    params->_result = (pnvmlDeviceGetMigMode
        ? pnvmlDeviceGetMigMode(params->device, params->currentMode, params->pendingMode)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpmMetricsGet)(nvmlGpmMetricsGet_t *metricsGet) = NULL;

static NTSTATUS wine_nvmlGpmMetricsGet(void *args)
{
    struct nvmlGpmMetricsGet_params *params = args;
    params->_result = (pnvmlGpmMetricsGet
        ? pnvmlGpmMetricsGet(params->metricsGet)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpmSampleFree)(nvmlGpmSample_t gpmSample) = NULL;

static NTSTATUS wine_nvmlGpmSampleFree(void *args)
{
    struct nvmlGpmSampleFree_params *params = args;
    params->_result = (pnvmlGpmSampleFree
        ? pnvmlGpmSampleFree(params->gpmSample)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpmSampleAlloc)(nvmlGpmSample_t *gpmSample) = NULL;

static NTSTATUS wine_nvmlGpmSampleAlloc(void *args)
{
    struct nvmlGpmSampleAlloc_params *params = args;
    params->_result = (pnvmlGpmSampleAlloc
        ? pnvmlGpmSampleAlloc(params->gpmSample)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpmSampleGet)(nvmlDevice_t device, nvmlGpmSample_t gpmSample) = NULL;

static NTSTATUS wine_nvmlGpmSampleGet(void *args)
{
    struct nvmlGpmSampleGet_params *params = args;
    params->_result = (pnvmlGpmSampleGet
        ? pnvmlGpmSampleGet(params->device, params->gpmSample)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpmMigSampleGet)(nvmlDevice_t device, unsigned int gpuInstanceId, nvmlGpmSample_t gpmSample) = NULL;

static NTSTATUS wine_nvmlGpmMigSampleGet(void *args)
{
    struct nvmlGpmMigSampleGet_params *params = args;
    params->_result = (pnvmlGpmMigSampleGet
        ? pnvmlGpmMigSampleGet(params->device, params->gpuInstanceId, params->gpmSample)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpmQueryDeviceSupport)(nvmlDevice_t device, nvmlGpmSupport_t *gpmSupport) = NULL;

static NTSTATUS wine_nvmlGpmQueryDeviceSupport(void *args)
{
    struct nvmlGpmQueryDeviceSupport_params *params = args;
    params->_result = (pnvmlGpmQueryDeviceSupport
        ? pnvmlGpmQueryDeviceSupport(params->device, params->gpmSupport)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpmQueryIfStreamingEnabled)(nvmlDevice_t device, unsigned int *state) = NULL;

static NTSTATUS wine_nvmlGpmQueryIfStreamingEnabled(void *args)
{
    struct nvmlGpmQueryIfStreamingEnabled_params *params = args;
    params->_result = (pnvmlGpmQueryIfStreamingEnabled
        ? pnvmlGpmQueryIfStreamingEnabled(params->device, params->state)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlGpmSetStreamingEnabled)(nvmlDevice_t device, unsigned int state) = NULL;

static NTSTATUS wine_nvmlGpmSetStreamingEnabled(void *args)
{
    struct nvmlGpmSetStreamingEnabled_params *params = args;
    params->_result = (pnvmlGpmSetStreamingEnabled
        ? pnvmlGpmSetStreamingEnabled(params->device, params->state)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCapabilities)(nvmlDevice_t device, nvmlDeviceCapabilities_t *caps) = NULL;

static NTSTATUS wine_nvmlDeviceGetCapabilities(void *args)
{
    struct nvmlDeviceGetCapabilities_params *params = args;
    params->_result = (pnvmlDeviceGetCapabilities
        ? pnvmlDeviceGetCapabilities(params->device, params->caps)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceWorkloadPowerProfileGetProfilesInfo)(nvmlDevice_t device, nvmlWorkloadPowerProfileProfilesInfo_t *profilesInfo) = NULL;

static NTSTATUS wine_nvmlDeviceWorkloadPowerProfileGetProfilesInfo(void *args)
{
    struct nvmlDeviceWorkloadPowerProfileGetProfilesInfo_params *params = args;
    params->_result = (pnvmlDeviceWorkloadPowerProfileGetProfilesInfo
        ? pnvmlDeviceWorkloadPowerProfileGetProfilesInfo(params->device, params->profilesInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceWorkloadPowerProfileGetCurrentProfiles)(nvmlDevice_t device, nvmlWorkloadPowerProfileCurrentProfiles_t *currentProfiles) = NULL;

static NTSTATUS wine_nvmlDeviceWorkloadPowerProfileGetCurrentProfiles(void *args)
{
    struct nvmlDeviceWorkloadPowerProfileGetCurrentProfiles_params *params = args;
    params->_result = (pnvmlDeviceWorkloadPowerProfileGetCurrentProfiles
        ? pnvmlDeviceWorkloadPowerProfileGetCurrentProfiles(params->device, params->currentProfiles)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceWorkloadPowerProfileSetRequestedProfiles)(nvmlDevice_t device, nvmlWorkloadPowerProfileRequestedProfiles_t *requestedProfiles) = NULL;

static NTSTATUS wine_nvmlDeviceWorkloadPowerProfileSetRequestedProfiles(void *args)
{
    struct nvmlDeviceWorkloadPowerProfileSetRequestedProfiles_params *params = args;
    params->_result = (pnvmlDeviceWorkloadPowerProfileSetRequestedProfiles
        ? pnvmlDeviceWorkloadPowerProfileSetRequestedProfiles(params->device, params->requestedProfiles)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceWorkloadPowerProfileClearRequestedProfiles)(nvmlDevice_t device, nvmlWorkloadPowerProfileRequestedProfiles_t *requestedProfiles) = NULL;

static NTSTATUS wine_nvmlDeviceWorkloadPowerProfileClearRequestedProfiles(void *args)
{
    struct nvmlDeviceWorkloadPowerProfileClearRequestedProfiles_params *params = args;
    params->_result = (pnvmlDeviceWorkloadPowerProfileClearRequestedProfiles
        ? pnvmlDeviceWorkloadPowerProfileClearRequestedProfiles(params->device, params->requestedProfiles)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceWorkloadPowerProfileUpdateProfiles_v1)(nvmlDevice_t device, nvmlWorkloadPowerProfileUpdateProfiles_v1_t *updateProfiles) = NULL;

static NTSTATUS wine_nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1(void *args)
{
    struct nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1_params *params = args;
    params->_result = (pnvmlDeviceWorkloadPowerProfileUpdateProfiles_v1
        ? pnvmlDeviceWorkloadPowerProfileUpdateProfiles_v1(params->device, params->updateProfiles)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDevicePowerSmoothingActivatePresetProfile)(nvmlDevice_t device, nvmlPowerSmoothingProfile_t *profile) = NULL;

static NTSTATUS wine_nvmlDevicePowerSmoothingActivatePresetProfile(void *args)
{
    struct nvmlDevicePowerSmoothingActivatePresetProfile_params *params = args;
    params->_result = (pnvmlDevicePowerSmoothingActivatePresetProfile
        ? pnvmlDevicePowerSmoothingActivatePresetProfile(params->device, params->profile)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDevicePowerSmoothingUpdatePresetProfileParam)(nvmlDevice_t device, nvmlPowerSmoothingProfile_t *profile) = NULL;

static NTSTATUS wine_nvmlDevicePowerSmoothingUpdatePresetProfileParam(void *args)
{
    struct nvmlDevicePowerSmoothingUpdatePresetProfileParam_params *params = args;
    params->_result = (pnvmlDevicePowerSmoothingUpdatePresetProfileParam
        ? pnvmlDevicePowerSmoothingUpdatePresetProfileParam(params->device, params->profile)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDevicePowerSmoothingSetState)(nvmlDevice_t device, nvmlPowerSmoothingState_t *state) = NULL;

static NTSTATUS wine_nvmlDevicePowerSmoothingSetState(void *args)
{
    struct nvmlDevicePowerSmoothingSetState_params *params = args;
    params->_result = (pnvmlDevicePowerSmoothingSetState
        ? pnvmlDevicePowerSmoothingSetState(params->device, params->state)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetSramUniqueUncorrectedEccErrorCounts)(nvmlDevice_t device, nvmlEccSramUniqueUncorrectedErrorCounts_t *errorCounts) = NULL;

static NTSTATUS wine_nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts(void *args)
{
    struct nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts_params *params = args;
    params->_result = (pnvmlDeviceGetSramUniqueUncorrectedEccErrorCounts
        ? pnvmlDeviceGetSramUniqueUncorrectedEccErrorCounts(params->device, params->errorCounts)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlInit)(void) = NULL;

static NTSTATUS wine_nvmlInit(void *args)
{
    nvmlReturn_t *result = args;
    *result = (pnvmlInit
        ? pnvmlInit()
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetCount)(unsigned int *deviceCount) = NULL;

static NTSTATUS wine_nvmlDeviceGetCount(void *args)
{
    struct nvmlDeviceGetCount_params *params = args;
    params->_result = (pnvmlDeviceGetCount
        ? pnvmlDeviceGetCount(params->deviceCount)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetHandleByIndex)(unsigned int index, nvmlDevice_t *device) = NULL;

static NTSTATUS wine_nvmlDeviceGetHandleByIndex(void *args)
{
    struct nvmlDeviceGetHandleByIndex_params *params = args;
    params->_result = (pnvmlDeviceGetHandleByIndex
        ? pnvmlDeviceGetHandleByIndex(params->index, params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetHandleByPciBusId)(const char *pciBusId, nvmlDevice_t *device) = NULL;

static NTSTATUS wine_nvmlDeviceGetHandleByPciBusId(void *args)
{
    struct nvmlDeviceGetHandleByPciBusId_params *params = args;
    params->_result = (pnvmlDeviceGetHandleByPciBusId
        ? pnvmlDeviceGetHandleByPciBusId(params->pciBusId, params->device)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPciInfo)(nvmlDevice_t device, nvmlPciInfo_t *pci) = NULL;

static NTSTATUS wine_nvmlDeviceGetPciInfo(void *args)
{
    struct nvmlDeviceGetPciInfo_params *params = args;
    params->_result = (pnvmlDeviceGetPciInfo
        ? pnvmlDeviceGetPciInfo(params->device, params->pci)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetPciInfo_v2)(nvmlDevice_t device, nvmlPciInfo_t *pci) = NULL;

static NTSTATUS wine_nvmlDeviceGetPciInfo_v2(void *args)
{
    struct nvmlDeviceGetPciInfo_v2_params *params = args;
    params->_result = (pnvmlDeviceGetPciInfo_v2
        ? pnvmlDeviceGetPciInfo_v2(params->device, params->pci)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetNvLinkRemotePciInfo)(nvmlDevice_t device, unsigned int link, nvmlPciInfo_t *pci) = NULL;

static NTSTATUS wine_nvmlDeviceGetNvLinkRemotePciInfo(void *args)
{
    struct nvmlDeviceGetNvLinkRemotePciInfo_params *params = args;
    params->_result = (pnvmlDeviceGetNvLinkRemotePciInfo
        ? pnvmlDeviceGetNvLinkRemotePciInfo(params->device, params->link, params->pci)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGridLicensableFeatures)(nvmlDevice_t device, nvmlGridLicensableFeatures_t *pGridLicensableFeatures) = NULL;

static NTSTATUS wine_nvmlDeviceGetGridLicensableFeatures(void *args)
{
    struct nvmlDeviceGetGridLicensableFeatures_params *params = args;
    params->_result = (pnvmlDeviceGetGridLicensableFeatures
        ? pnvmlDeviceGetGridLicensableFeatures(params->device, params->pGridLicensableFeatures)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGridLicensableFeatures_v2)(nvmlDevice_t device, nvmlGridLicensableFeatures_t *pGridLicensableFeatures) = NULL;

static NTSTATUS wine_nvmlDeviceGetGridLicensableFeatures_v2(void *args)
{
    struct nvmlDeviceGetGridLicensableFeatures_v2_params *params = args;
    params->_result = (pnvmlDeviceGetGridLicensableFeatures_v2
        ? pnvmlDeviceGetGridLicensableFeatures_v2(params->device, params->pGridLicensableFeatures)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGridLicensableFeatures_v3)(nvmlDevice_t device, nvmlGridLicensableFeatures_t *pGridLicensableFeatures) = NULL;

static NTSTATUS wine_nvmlDeviceGetGridLicensableFeatures_v3(void *args)
{
    struct nvmlDeviceGetGridLicensableFeatures_v3_params *params = args;
    params->_result = (pnvmlDeviceGetGridLicensableFeatures_v3
        ? pnvmlDeviceGetGridLicensableFeatures_v3(params->device, params->pGridLicensableFeatures)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlEventSetWait)(nvmlEventSet_t set, nvmlEventData_t * data, unsigned int timeoutms) = NULL;

static NTSTATUS wine_nvmlEventSetWait(void *args)
{
    struct nvmlEventSetWait_params *params = args;
    params->_result = (pnvmlEventSetWait
        ? pnvmlEventSetWait(params->set, params->data, params->timeoutms)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetComputeRunningProcesses)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v1_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetComputeRunningProcesses(void *args)
{
    struct nvmlDeviceGetComputeRunningProcesses_params *params = args;
    params->_result = (pnvmlDeviceGetComputeRunningProcesses
        ? pnvmlDeviceGetComputeRunningProcesses(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetComputeRunningProcesses_v2)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v2_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetComputeRunningProcesses_v2(void *args)
{
    struct nvmlDeviceGetComputeRunningProcesses_v2_params *params = args;
    params->_result = (pnvmlDeviceGetComputeRunningProcesses_v2
        ? pnvmlDeviceGetComputeRunningProcesses_v2(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGraphicsRunningProcesses)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v1_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetGraphicsRunningProcesses(void *args)
{
    struct nvmlDeviceGetGraphicsRunningProcesses_params *params = args;
    params->_result = (pnvmlDeviceGetGraphicsRunningProcesses
        ? pnvmlDeviceGetGraphicsRunningProcesses(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetGraphicsRunningProcesses_v2)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v2_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetGraphicsRunningProcesses_v2(void *args)
{
    struct nvmlDeviceGetGraphicsRunningProcesses_v2_params *params = args;
    params->_result = (pnvmlDeviceGetGraphicsRunningProcesses_v2
        ? pnvmlDeviceGetGraphicsRunningProcesses_v2(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMPSComputeRunningProcesses)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v1_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetMPSComputeRunningProcesses(void *args)
{
    struct nvmlDeviceGetMPSComputeRunningProcesses_params *params = args;
    params->_result = (pnvmlDeviceGetMPSComputeRunningProcesses
        ? pnvmlDeviceGetMPSComputeRunningProcesses(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlDeviceGetMPSComputeRunningProcesses_v2)(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v2_t *infos) = NULL;

static NTSTATUS wine_nvmlDeviceGetMPSComputeRunningProcesses_v2(void *args)
{
    struct nvmlDeviceGetMPSComputeRunningProcesses_v2_params *params = args;
    params->_result = (pnvmlDeviceGetMPSComputeRunningProcesses_v2
        ? pnvmlDeviceGetMPSComputeRunningProcesses_v2(params->device, params->infoCount, params->infos)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static nvmlReturn_t (*pnvmlVgpuInstanceGetLicenseInfo)(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuLicenseInfo_t *licenseInfo) = NULL;

static NTSTATUS wine_nvmlVgpuInstanceGetLicenseInfo(void *args)
{
    struct nvmlVgpuInstanceGetLicenseInfo_params *params = args;
    params->_result = (pnvmlVgpuInstanceGetLicenseInfo
        ? pnvmlVgpuInstanceGetLicenseInfo(params->vgpuInstance, params->licenseInfo)
        : NVML_ERROR_FUNCTION_NOT_FOUND);
    return STATUS_SUCCESS;
}

static NTSTATUS attach(void *args)
{
    if (!(libnvidia_ml_handle = dlopen("libnvidia-ml.so.1", RTLD_NOW))) return STATUS_DLL_NOT_FOUND;

#define TRY_LOAD_FUNCPTR(f) *(void **)(&p##f) = dlsym(libnvidia_ml_handle, #f)

    TRY_LOAD_FUNCPTR(nvmlErrorString);
    TRY_LOAD_FUNCPTR(nvmlInit_v2);
    TRY_LOAD_FUNCPTR(nvmlInitWithFlags);
    TRY_LOAD_FUNCPTR(nvmlShutdown);
    TRY_LOAD_FUNCPTR(nvmlSystemGetDriverVersion);
    TRY_LOAD_FUNCPTR(nvmlSystemGetNVMLVersion);
    TRY_LOAD_FUNCPTR(nvmlSystemGetCudaDriverVersion);
    TRY_LOAD_FUNCPTR(nvmlSystemGetCudaDriverVersion_v2);
    TRY_LOAD_FUNCPTR(nvmlSystemGetProcessName);
    TRY_LOAD_FUNCPTR(nvmlSystemGetHicVersion);
    TRY_LOAD_FUNCPTR(nvmlSystemGetDriverBranch);
    TRY_LOAD_FUNCPTR(nvmlUnitGetCount);
    TRY_LOAD_FUNCPTR(nvmlUnitGetHandleByIndex);
    TRY_LOAD_FUNCPTR(nvmlUnitGetUnitInfo);
    TRY_LOAD_FUNCPTR(nvmlUnitGetLedState);
    TRY_LOAD_FUNCPTR(nvmlUnitGetPsuInfo);
    TRY_LOAD_FUNCPTR(nvmlUnitGetTemperature);
    TRY_LOAD_FUNCPTR(nvmlUnitGetFanSpeedInfo);
    TRY_LOAD_FUNCPTR(nvmlUnitGetDevices);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCount_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetHandleByIndex_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetHandleBySerial);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetHandleByUUID);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetHandleByUUIDV);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetHandleByPciBusId_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetName);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetBrand);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetIndex);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSerial);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetModuleId);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetC2cModeInfoV);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNumaNodeId);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetRepairStatus);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetUnrepairableMemoryFlag_v1);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetP2PStatus);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetUUID);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetBoardPartNumber);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetInforomVersion);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetInforomImageVersion);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetInforomConfigurationChecksum);
    TRY_LOAD_FUNCPTR(nvmlDeviceValidateInforom);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetLastBBXFlushTime);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetDisplayMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetDisplayActive);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPciInfoExt);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPciInfo_v3);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMaxPcieLinkGeneration);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGpuMaxPcieLinkGeneration);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMaxPcieLinkWidth);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCurrPcieLinkGeneration);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCurrPcieLinkWidth);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPcieThroughput);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPcieReplayCounter);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetClockInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMaxClockInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGpcClkVfOffset);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetApplicationsClock);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetDefaultApplicationsClock);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetClock);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMaxCustomerBoostClock);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSupportedMemoryClocks);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSupportedGraphicsClocks);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetAutoBoostedClocksEnabled);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetFanSpeed);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetFanSpeed_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetFanSpeedRPM);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetTargetFanSpeed);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMinMaxFanSpeed);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetFanControlPolicy_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNumFans);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetTemperature);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCoolerInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetTemperatureV);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetTemperatureThreshold);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMarginTemperature);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetThermalSettings);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPerformanceState);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCurrentClocksEventReasons);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCurrentClocksThrottleReasons);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSupportedClocksEventReasons);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSupportedClocksThrottleReasons);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPowerState);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetDynamicPstatesInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMemClkVfOffset);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMinMaxClockOfPState);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSupportedPerformanceStates);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGpcClkMinMaxVfOffset);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMemClkMinMaxVfOffset);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetClockOffsets);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetClockOffsets);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPerformanceModes);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCurrentClockFreqs);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPowerManagementMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPowerManagementLimit);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPowerManagementLimitConstraints);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPowerManagementDefaultLimit);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPowerUsage);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPowerMizerMode_v1);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetPowerMizerMode_v1);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetTotalEnergyConsumption);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetEnforcedPowerLimit);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGpuOperationMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMemoryInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMemoryInfo_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetComputeMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCudaComputeCapability);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetDramEncryptionMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetDramEncryptionMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetEccMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetDefaultEccMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetBoardId);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMultiGpuBoard);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetTotalEccErrors);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetDetailedEccErrors);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMemoryErrorCounter);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetUtilizationRates);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetEncoderUtilization);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetEncoderCapacity);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetEncoderStats);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetEncoderSessions);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetDecoderUtilization);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetJpgUtilization);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetOfaUtilization);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetFBCStats);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetFBCSessions);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVbiosVersion);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetBridgeChipInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetComputeRunningProcesses_v3);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGraphicsRunningProcesses_v3);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMPSComputeRunningProcesses_v3);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetRunningProcessDetailList);
    TRY_LOAD_FUNCPTR(nvmlDeviceOnSameBoard);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetAPIRestriction);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSamples);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetBAR1MemoryInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetViolationStatus);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetIrqNum);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNumGpuCores);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPowerSource);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMemoryBusWidth);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPcieLinkMaxSpeed);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPcieSpeed);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetAdaptiveClockInfoStatus);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetBusType);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGpuFabricInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGpuFabricInfoV);
    TRY_LOAD_FUNCPTR(nvmlSystemGetConfComputeCapabilities);
    TRY_LOAD_FUNCPTR(nvmlSystemGetConfComputeState);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetConfComputeMemSizeInfo);
    TRY_LOAD_FUNCPTR(nvmlSystemGetConfComputeGpusReadyState);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetConfComputeProtectedMemoryUsage);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetConfComputeGpuCertificate);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetConfComputeGpuAttestationReport);
    TRY_LOAD_FUNCPTR(nvmlSystemGetConfComputeKeyRotationThresholdInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetConfComputeUnprotectedMemSize);
    TRY_LOAD_FUNCPTR(nvmlSystemSetConfComputeGpusReadyState);
    TRY_LOAD_FUNCPTR(nvmlSystemSetConfComputeKeyRotationThresholdInfo);
    TRY_LOAD_FUNCPTR(nvmlSystemGetConfComputeSettings);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGspFirmwareVersion);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGspFirmwareMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSramEccErrorStatus);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetPowerManagementLimit_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetAccountingMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetAccountingStats);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetAccountingPids);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetAccountingBufferSize);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetRetiredPages);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetRetiredPages_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetRetiredPagesPendingStatus);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetRemappedRows);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetRowRemapperHistogram);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetArchitecture);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetProcessUtilization);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetProcessesUtilizationInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPlatformInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPdi);
    TRY_LOAD_FUNCPTR(nvmlDeviceResetApplicationsClocks);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetAutoBoostedClocksEnabled);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetDefaultFanSpeed_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetFanControlPolicy);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetTemperatureThreshold);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetFanSpeed_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetGpcClkVfOffset);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetMemClkVfOffset);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkState);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkVersion);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkCapability);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkRemotePciInfo_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkErrorCounter);
    TRY_LOAD_FUNCPTR(nvmlDeviceResetNvLinkErrorCounters);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetNvLinkUtilizationControl);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkUtilizationControl);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkUtilizationCounter);
    TRY_LOAD_FUNCPTR(nvmlDeviceFreezeNvLinkUtilizationCounter);
    TRY_LOAD_FUNCPTR(nvmlDeviceResetNvLinkUtilizationCounter);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkRemoteDeviceType);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetNvLinkDeviceLowPowerThreshold);
    TRY_LOAD_FUNCPTR(nvmlSystemSetNvlinkBwMode);
    TRY_LOAD_FUNCPTR(nvmlSystemGetNvlinkBwMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvlinkSupportedBwModes);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvlinkBwMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetNvlinkBwMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkInfo);
    TRY_LOAD_FUNCPTR(nvmlEventSetCreate);
    TRY_LOAD_FUNCPTR(nvmlEventSetWait_v2);
    TRY_LOAD_FUNCPTR(nvmlEventSetFree);
    TRY_LOAD_FUNCPTR(nvmlSystemEventSetCreate);
    TRY_LOAD_FUNCPTR(nvmlSystemEventSetFree);
    TRY_LOAD_FUNCPTR(nvmlSystemRegisterEvents);
    TRY_LOAD_FUNCPTR(nvmlSystemEventSetWait);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetFieldValues);
    TRY_LOAD_FUNCPTR(nvmlDeviceClearFieldValues);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVirtualizationMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetHostVgpuMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetVirtualizationMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuHeterogeneousMode);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetVgpuHeterogeneousMode);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetPlacementId);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuTypeSupportedPlacements);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuTypeCreatablePlacements);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetGspHeapSize);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetFbReservation);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetRuntimeStateSize);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetVgpuCapabilities);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGridLicensableFeatures_v4);
    TRY_LOAD_FUNCPTR(nvmlGetVgpuDriverCapabilities);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuCapabilities);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSupportedVgpus);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCreatableVgpus);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetClass);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetName);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetGpuInstanceProfileId);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetDeviceID);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetFramebufferSize);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetNumDisplayHeads);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetResolution);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetLicense);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetFrameRateLimit);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetMaxInstances);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetMaxInstancesPerVm);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetBAR1Info);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetActiveVgpus);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetVmID);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetUUID);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetVmDriverVersion);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetFbUsage);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetLicenseStatus);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetType);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetFrameRateLimit);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetEccMode);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetEncoderCapacity);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceSetEncoderCapacity);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetEncoderStats);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetEncoderSessions);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetFBCStats);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetFBCSessions);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetGpuInstanceId);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetGpuPciId);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetCapabilities);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetMdevUUID);
    TRY_LOAD_FUNCPTR(nvmlGpuInstanceGetCreatableVgpus);
    TRY_LOAD_FUNCPTR(nvmlVgpuTypeGetMaxInstancesPerGpuInstance);
    TRY_LOAD_FUNCPTR(nvmlGpuInstanceGetActiveVgpus);
    TRY_LOAD_FUNCPTR(nvmlGpuInstanceSetVgpuSchedulerState);
    TRY_LOAD_FUNCPTR(nvmlGpuInstanceGetVgpuSchedulerState);
    TRY_LOAD_FUNCPTR(nvmlGpuInstanceGetVgpuSchedulerLog);
    TRY_LOAD_FUNCPTR(nvmlGpuInstanceGetVgpuTypeCreatablePlacements);
    TRY_LOAD_FUNCPTR(nvmlGpuInstanceGetVgpuHeterogeneousMode);
    TRY_LOAD_FUNCPTR(nvmlGpuInstanceSetVgpuHeterogeneousMode);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetMetadata);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuMetadata);
    TRY_LOAD_FUNCPTR(nvmlGetVgpuCompatibility);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPgpuMetadataString);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuSchedulerLog);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuSchedulerState);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuSchedulerCapabilities);
    TRY_LOAD_FUNCPTR(nvmlDeviceSetVgpuSchedulerState);
    TRY_LOAD_FUNCPTR(nvmlGetVgpuVersion);
    TRY_LOAD_FUNCPTR(nvmlSetVgpuVersion);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuUtilization);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuInstancesUtilizationInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuProcessUtilization);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetVgpuProcessesUtilizationInfo);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetAccountingMode);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetAccountingPids);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetAccountingStats);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceClearAccountingPids);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetLicenseInfo_v2);
    TRY_LOAD_FUNCPTR(nvmlGetExcludedDeviceCount);
    TRY_LOAD_FUNCPTR(nvmlGetExcludedDeviceInfoByIndex);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMigMode);
    TRY_LOAD_FUNCPTR(nvmlGpmMetricsGet);
    TRY_LOAD_FUNCPTR(nvmlGpmSampleFree);
    TRY_LOAD_FUNCPTR(nvmlGpmSampleAlloc);
    TRY_LOAD_FUNCPTR(nvmlGpmSampleGet);
    TRY_LOAD_FUNCPTR(nvmlGpmMigSampleGet);
    TRY_LOAD_FUNCPTR(nvmlGpmQueryDeviceSupport);
    TRY_LOAD_FUNCPTR(nvmlGpmQueryIfStreamingEnabled);
    TRY_LOAD_FUNCPTR(nvmlGpmSetStreamingEnabled);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCapabilities);
    TRY_LOAD_FUNCPTR(nvmlDeviceWorkloadPowerProfileGetProfilesInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceWorkloadPowerProfileGetCurrentProfiles);
    TRY_LOAD_FUNCPTR(nvmlDeviceWorkloadPowerProfileSetRequestedProfiles);
    TRY_LOAD_FUNCPTR(nvmlDeviceWorkloadPowerProfileClearRequestedProfiles);
    TRY_LOAD_FUNCPTR(nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1);
    TRY_LOAD_FUNCPTR(nvmlDevicePowerSmoothingActivatePresetProfile);
    TRY_LOAD_FUNCPTR(nvmlDevicePowerSmoothingUpdatePresetProfileParam);
    TRY_LOAD_FUNCPTR(nvmlDevicePowerSmoothingSetState);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts);
    TRY_LOAD_FUNCPTR(nvmlInit);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetCount);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetHandleByIndex);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetHandleByPciBusId);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPciInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetPciInfo_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetNvLinkRemotePciInfo);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGridLicensableFeatures);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGridLicensableFeatures_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGridLicensableFeatures_v3);
    TRY_LOAD_FUNCPTR(nvmlEventSetWait);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetComputeRunningProcesses);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetComputeRunningProcesses_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGraphicsRunningProcesses);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetGraphicsRunningProcesses_v2);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMPSComputeRunningProcesses);
    TRY_LOAD_FUNCPTR(nvmlDeviceGetMPSComputeRunningProcesses_v2);
    TRY_LOAD_FUNCPTR(nvmlVgpuInstanceGetLicenseInfo);

#undef TRY_LOAD_FUNCPTR

    return STATUS_SUCCESS;
}

static NTSTATUS detach(void *args)
{
    dlclose(libnvidia_ml_handle);
    return STATUS_SUCCESS;
}

const unixlib_entry_t __wine_unix_call_funcs[] =
{
    attach,
    detach,
    wine_nvmlErrorString,
    wine_nvmlInit_v2,
    wine_nvmlInitWithFlags,
    wine_nvmlShutdown,
    wine_nvmlSystemGetDriverVersion,
    wine_nvmlSystemGetNVMLVersion,
    wine_nvmlSystemGetCudaDriverVersion,
    wine_nvmlSystemGetCudaDriverVersion_v2,
    wine_nvmlSystemGetProcessName,
    wine_nvmlSystemGetHicVersion,
    wine_nvmlSystemGetDriverBranch,
    wine_nvmlUnitGetCount,
    wine_nvmlUnitGetHandleByIndex,
    wine_nvmlUnitGetUnitInfo,
    wine_nvmlUnitGetLedState,
    wine_nvmlUnitGetPsuInfo,
    wine_nvmlUnitGetTemperature,
    wine_nvmlUnitGetFanSpeedInfo,
    wine_nvmlUnitGetDevices,
    wine_nvmlDeviceGetCount_v2,
    wine_nvmlDeviceGetHandleByIndex_v2,
    wine_nvmlDeviceGetHandleBySerial,
    wine_nvmlDeviceGetHandleByUUID,
    wine_nvmlDeviceGetHandleByUUIDV,
    wine_nvmlDeviceGetHandleByPciBusId_v2,
    wine_nvmlDeviceGetName,
    wine_nvmlDeviceGetBrand,
    wine_nvmlDeviceGetIndex,
    wine_nvmlDeviceGetSerial,
    wine_nvmlDeviceGetModuleId,
    wine_nvmlDeviceGetC2cModeInfoV,
    wine_nvmlDeviceGetNumaNodeId,
    wine_nvmlDeviceGetRepairStatus,
    wine_nvmlDeviceGetUnrepairableMemoryFlag_v1,
    wine_nvmlDeviceGetP2PStatus,
    wine_nvmlDeviceGetUUID,
    wine_nvmlDeviceGetBoardPartNumber,
    wine_nvmlDeviceGetInforomVersion,
    wine_nvmlDeviceGetInforomImageVersion,
    wine_nvmlDeviceGetInforomConfigurationChecksum,
    wine_nvmlDeviceValidateInforom,
    wine_nvmlDeviceGetLastBBXFlushTime,
    wine_nvmlDeviceGetDisplayMode,
    wine_nvmlDeviceGetDisplayActive,
    wine_nvmlDeviceGetPciInfoExt,
    wine_nvmlDeviceGetPciInfo_v3,
    wine_nvmlDeviceGetMaxPcieLinkGeneration,
    wine_nvmlDeviceGetGpuMaxPcieLinkGeneration,
    wine_nvmlDeviceGetMaxPcieLinkWidth,
    wine_nvmlDeviceGetCurrPcieLinkGeneration,
    wine_nvmlDeviceGetCurrPcieLinkWidth,
    wine_nvmlDeviceGetPcieThroughput,
    wine_nvmlDeviceGetPcieReplayCounter,
    wine_nvmlDeviceGetClockInfo,
    wine_nvmlDeviceGetMaxClockInfo,
    wine_nvmlDeviceGetGpcClkVfOffset,
    wine_nvmlDeviceGetApplicationsClock,
    wine_nvmlDeviceGetDefaultApplicationsClock,
    wine_nvmlDeviceGetClock,
    wine_nvmlDeviceGetMaxCustomerBoostClock,
    wine_nvmlDeviceGetSupportedMemoryClocks,
    wine_nvmlDeviceGetSupportedGraphicsClocks,
    wine_nvmlDeviceGetAutoBoostedClocksEnabled,
    wine_nvmlDeviceGetFanSpeed,
    wine_nvmlDeviceGetFanSpeed_v2,
    wine_nvmlDeviceGetFanSpeedRPM,
    wine_nvmlDeviceGetTargetFanSpeed,
    wine_nvmlDeviceGetMinMaxFanSpeed,
    wine_nvmlDeviceGetFanControlPolicy_v2,
    wine_nvmlDeviceGetNumFans,
    wine_nvmlDeviceGetTemperature,
    wine_nvmlDeviceGetCoolerInfo,
    wine_nvmlDeviceGetTemperatureV,
    wine_nvmlDeviceGetTemperatureThreshold,
    wine_nvmlDeviceGetMarginTemperature,
    wine_nvmlDeviceGetThermalSettings,
    wine_nvmlDeviceGetPerformanceState,
    wine_nvmlDeviceGetCurrentClocksEventReasons,
    wine_nvmlDeviceGetCurrentClocksThrottleReasons,
    wine_nvmlDeviceGetSupportedClocksEventReasons,
    wine_nvmlDeviceGetSupportedClocksThrottleReasons,
    wine_nvmlDeviceGetPowerState,
    wine_nvmlDeviceGetDynamicPstatesInfo,
    wine_nvmlDeviceGetMemClkVfOffset,
    wine_nvmlDeviceGetMinMaxClockOfPState,
    wine_nvmlDeviceGetSupportedPerformanceStates,
    wine_nvmlDeviceGetGpcClkMinMaxVfOffset,
    wine_nvmlDeviceGetMemClkMinMaxVfOffset,
    wine_nvmlDeviceGetClockOffsets,
    wine_nvmlDeviceSetClockOffsets,
    wine_nvmlDeviceGetPerformanceModes,
    wine_nvmlDeviceGetCurrentClockFreqs,
    wine_nvmlDeviceGetPowerManagementMode,
    wine_nvmlDeviceGetPowerManagementLimit,
    wine_nvmlDeviceGetPowerManagementLimitConstraints,
    wine_nvmlDeviceGetPowerManagementDefaultLimit,
    wine_nvmlDeviceGetPowerUsage,
    wine_nvmlDeviceGetPowerMizerMode_v1,
    wine_nvmlDeviceSetPowerMizerMode_v1,
    wine_nvmlDeviceGetTotalEnergyConsumption,
    wine_nvmlDeviceGetEnforcedPowerLimit,
    wine_nvmlDeviceGetGpuOperationMode,
    wine_nvmlDeviceGetMemoryInfo,
    wine_nvmlDeviceGetMemoryInfo_v2,
    wine_nvmlDeviceGetComputeMode,
    wine_nvmlDeviceGetCudaComputeCapability,
    wine_nvmlDeviceGetDramEncryptionMode,
    wine_nvmlDeviceSetDramEncryptionMode,
    wine_nvmlDeviceGetEccMode,
    wine_nvmlDeviceGetDefaultEccMode,
    wine_nvmlDeviceGetBoardId,
    wine_nvmlDeviceGetMultiGpuBoard,
    wine_nvmlDeviceGetTotalEccErrors,
    wine_nvmlDeviceGetDetailedEccErrors,
    wine_nvmlDeviceGetMemoryErrorCounter,
    wine_nvmlDeviceGetUtilizationRates,
    wine_nvmlDeviceGetEncoderUtilization,
    wine_nvmlDeviceGetEncoderCapacity,
    wine_nvmlDeviceGetEncoderStats,
    wine_nvmlDeviceGetEncoderSessions,
    wine_nvmlDeviceGetDecoderUtilization,
    wine_nvmlDeviceGetJpgUtilization,
    wine_nvmlDeviceGetOfaUtilization,
    wine_nvmlDeviceGetFBCStats,
    wine_nvmlDeviceGetFBCSessions,
    wine_nvmlDeviceGetVbiosVersion,
    wine_nvmlDeviceGetBridgeChipInfo,
    wine_nvmlDeviceGetComputeRunningProcesses_v3,
    wine_nvmlDeviceGetGraphicsRunningProcesses_v3,
    wine_nvmlDeviceGetMPSComputeRunningProcesses_v3,
    wine_nvmlDeviceGetRunningProcessDetailList,
    wine_nvmlDeviceOnSameBoard,
    wine_nvmlDeviceGetAPIRestriction,
    wine_nvmlDeviceGetSamples,
    wine_nvmlDeviceGetBAR1MemoryInfo,
    wine_nvmlDeviceGetViolationStatus,
    wine_nvmlDeviceGetIrqNum,
    wine_nvmlDeviceGetNumGpuCores,
    wine_nvmlDeviceGetPowerSource,
    wine_nvmlDeviceGetMemoryBusWidth,
    wine_nvmlDeviceGetPcieLinkMaxSpeed,
    wine_nvmlDeviceGetPcieSpeed,
    wine_nvmlDeviceGetAdaptiveClockInfoStatus,
    wine_nvmlDeviceGetBusType,
    wine_nvmlDeviceGetGpuFabricInfo,
    wine_nvmlDeviceGetGpuFabricInfoV,
    wine_nvmlSystemGetConfComputeCapabilities,
    wine_nvmlSystemGetConfComputeState,
    wine_nvmlDeviceGetConfComputeMemSizeInfo,
    wine_nvmlSystemGetConfComputeGpusReadyState,
    wine_nvmlDeviceGetConfComputeProtectedMemoryUsage,
    wine_nvmlDeviceGetConfComputeGpuCertificate,
    wine_nvmlDeviceGetConfComputeGpuAttestationReport,
    wine_nvmlSystemGetConfComputeKeyRotationThresholdInfo,
    wine_nvmlDeviceSetConfComputeUnprotectedMemSize,
    wine_nvmlSystemSetConfComputeGpusReadyState,
    wine_nvmlSystemSetConfComputeKeyRotationThresholdInfo,
    wine_nvmlSystemGetConfComputeSettings,
    wine_nvmlDeviceGetGspFirmwareVersion,
    wine_nvmlDeviceGetGspFirmwareMode,
    wine_nvmlDeviceGetSramEccErrorStatus,
    wine_nvmlDeviceSetPowerManagementLimit_v2,
    wine_nvmlDeviceGetAccountingMode,
    wine_nvmlDeviceGetAccountingStats,
    wine_nvmlDeviceGetAccountingPids,
    wine_nvmlDeviceGetAccountingBufferSize,
    wine_nvmlDeviceGetRetiredPages,
    wine_nvmlDeviceGetRetiredPages_v2,
    wine_nvmlDeviceGetRetiredPagesPendingStatus,
    wine_nvmlDeviceGetRemappedRows,
    wine_nvmlDeviceGetRowRemapperHistogram,
    wine_nvmlDeviceGetArchitecture,
    wine_nvmlDeviceGetProcessUtilization,
    wine_nvmlDeviceGetProcessesUtilizationInfo,
    wine_nvmlDeviceGetPlatformInfo,
    wine_nvmlDeviceGetPdi,
    wine_nvmlDeviceResetApplicationsClocks,
    wine_nvmlDeviceSetAutoBoostedClocksEnabled,
    wine_nvmlDeviceSetDefaultFanSpeed_v2,
    wine_nvmlDeviceSetFanControlPolicy,
    wine_nvmlDeviceSetTemperatureThreshold,
    wine_nvmlDeviceSetFanSpeed_v2,
    wine_nvmlDeviceSetGpcClkVfOffset,
    wine_nvmlDeviceSetMemClkVfOffset,
    wine_nvmlDeviceGetNvLinkState,
    wine_nvmlDeviceGetNvLinkVersion,
    wine_nvmlDeviceGetNvLinkCapability,
    wine_nvmlDeviceGetNvLinkRemotePciInfo_v2,
    wine_nvmlDeviceGetNvLinkErrorCounter,
    wine_nvmlDeviceResetNvLinkErrorCounters,
    wine_nvmlDeviceSetNvLinkUtilizationControl,
    wine_nvmlDeviceGetNvLinkUtilizationControl,
    wine_nvmlDeviceGetNvLinkUtilizationCounter,
    wine_nvmlDeviceFreezeNvLinkUtilizationCounter,
    wine_nvmlDeviceResetNvLinkUtilizationCounter,
    wine_nvmlDeviceGetNvLinkRemoteDeviceType,
    wine_nvmlDeviceSetNvLinkDeviceLowPowerThreshold,
    wine_nvmlSystemSetNvlinkBwMode,
    wine_nvmlSystemGetNvlinkBwMode,
    wine_nvmlDeviceGetNvlinkSupportedBwModes,
    wine_nvmlDeviceGetNvlinkBwMode,
    wine_nvmlDeviceSetNvlinkBwMode,
    wine_nvmlDeviceGetNvLinkInfo,
    wine_nvmlEventSetCreate,
    wine_nvmlEventSetWait_v2,
    wine_nvmlEventSetFree,
    wine_nvmlSystemEventSetCreate,
    wine_nvmlSystemEventSetFree,
    wine_nvmlSystemRegisterEvents,
    wine_nvmlSystemEventSetWait,
    wine_nvmlDeviceGetFieldValues,
    wine_nvmlDeviceClearFieldValues,
    wine_nvmlDeviceGetVirtualizationMode,
    wine_nvmlDeviceGetHostVgpuMode,
    wine_nvmlDeviceSetVirtualizationMode,
    wine_nvmlDeviceGetVgpuHeterogeneousMode,
    wine_nvmlDeviceSetVgpuHeterogeneousMode,
    wine_nvmlVgpuInstanceGetPlacementId,
    wine_nvmlDeviceGetVgpuTypeSupportedPlacements,
    wine_nvmlDeviceGetVgpuTypeCreatablePlacements,
    wine_nvmlVgpuTypeGetGspHeapSize,
    wine_nvmlVgpuTypeGetFbReservation,
    wine_nvmlVgpuInstanceGetRuntimeStateSize,
    wine_nvmlDeviceSetVgpuCapabilities,
    wine_nvmlDeviceGetGridLicensableFeatures_v4,
    wine_nvmlGetVgpuDriverCapabilities,
    wine_nvmlDeviceGetVgpuCapabilities,
    wine_nvmlDeviceGetSupportedVgpus,
    wine_nvmlDeviceGetCreatableVgpus,
    wine_nvmlVgpuTypeGetClass,
    wine_nvmlVgpuTypeGetName,
    wine_nvmlVgpuTypeGetGpuInstanceProfileId,
    wine_nvmlVgpuTypeGetDeviceID,
    wine_nvmlVgpuTypeGetFramebufferSize,
    wine_nvmlVgpuTypeGetNumDisplayHeads,
    wine_nvmlVgpuTypeGetResolution,
    wine_nvmlVgpuTypeGetLicense,
    wine_nvmlVgpuTypeGetFrameRateLimit,
    wine_nvmlVgpuTypeGetMaxInstances,
    wine_nvmlVgpuTypeGetMaxInstancesPerVm,
    wine_nvmlVgpuTypeGetBAR1Info,
    wine_nvmlDeviceGetActiveVgpus,
    wine_nvmlVgpuInstanceGetVmID,
    wine_nvmlVgpuInstanceGetUUID,
    wine_nvmlVgpuInstanceGetVmDriverVersion,
    wine_nvmlVgpuInstanceGetFbUsage,
    wine_nvmlVgpuInstanceGetLicenseStatus,
    wine_nvmlVgpuInstanceGetType,
    wine_nvmlVgpuInstanceGetFrameRateLimit,
    wine_nvmlVgpuInstanceGetEccMode,
    wine_nvmlVgpuInstanceGetEncoderCapacity,
    wine_nvmlVgpuInstanceSetEncoderCapacity,
    wine_nvmlVgpuInstanceGetEncoderStats,
    wine_nvmlVgpuInstanceGetEncoderSessions,
    wine_nvmlVgpuInstanceGetFBCStats,
    wine_nvmlVgpuInstanceGetFBCSessions,
    wine_nvmlVgpuInstanceGetGpuInstanceId,
    wine_nvmlVgpuInstanceGetGpuPciId,
    wine_nvmlVgpuTypeGetCapabilities,
    wine_nvmlVgpuInstanceGetMdevUUID,
    wine_nvmlGpuInstanceGetCreatableVgpus,
    wine_nvmlVgpuTypeGetMaxInstancesPerGpuInstance,
    wine_nvmlGpuInstanceGetActiveVgpus,
    wine_nvmlGpuInstanceSetVgpuSchedulerState,
    wine_nvmlGpuInstanceGetVgpuSchedulerState,
    wine_nvmlGpuInstanceGetVgpuSchedulerLog,
    wine_nvmlGpuInstanceGetVgpuTypeCreatablePlacements,
    wine_nvmlGpuInstanceGetVgpuHeterogeneousMode,
    wine_nvmlGpuInstanceSetVgpuHeterogeneousMode,
    wine_nvmlVgpuInstanceGetMetadata,
    wine_nvmlDeviceGetVgpuMetadata,
    wine_nvmlGetVgpuCompatibility,
    wine_nvmlDeviceGetPgpuMetadataString,
    wine_nvmlDeviceGetVgpuSchedulerLog,
    wine_nvmlDeviceGetVgpuSchedulerState,
    wine_nvmlDeviceGetVgpuSchedulerCapabilities,
    wine_nvmlDeviceSetVgpuSchedulerState,
    wine_nvmlGetVgpuVersion,
    wine_nvmlSetVgpuVersion,
    wine_nvmlDeviceGetVgpuUtilization,
    wine_nvmlDeviceGetVgpuInstancesUtilizationInfo,
    wine_nvmlDeviceGetVgpuProcessUtilization,
    wine_nvmlDeviceGetVgpuProcessesUtilizationInfo,
    wine_nvmlVgpuInstanceGetAccountingMode,
    wine_nvmlVgpuInstanceGetAccountingPids,
    wine_nvmlVgpuInstanceGetAccountingStats,
    wine_nvmlVgpuInstanceClearAccountingPids,
    wine_nvmlVgpuInstanceGetLicenseInfo_v2,
    wine_nvmlGetExcludedDeviceCount,
    wine_nvmlGetExcludedDeviceInfoByIndex,
    wine_nvmlDeviceGetMigMode,
    wine_nvmlGpmMetricsGet,
    wine_nvmlGpmSampleFree,
    wine_nvmlGpmSampleAlloc,
    wine_nvmlGpmSampleGet,
    wine_nvmlGpmMigSampleGet,
    wine_nvmlGpmQueryDeviceSupport,
    wine_nvmlGpmQueryIfStreamingEnabled,
    wine_nvmlGpmSetStreamingEnabled,
    wine_nvmlDeviceGetCapabilities,
    wine_nvmlDeviceWorkloadPowerProfileGetProfilesInfo,
    wine_nvmlDeviceWorkloadPowerProfileGetCurrentProfiles,
    wine_nvmlDeviceWorkloadPowerProfileSetRequestedProfiles,
    wine_nvmlDeviceWorkloadPowerProfileClearRequestedProfiles,
    wine_nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1,
    wine_nvmlDevicePowerSmoothingActivatePresetProfile,
    wine_nvmlDevicePowerSmoothingUpdatePresetProfileParam,
    wine_nvmlDevicePowerSmoothingSetState,
    wine_nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts,
    wine_nvmlInit,
    wine_nvmlDeviceGetCount,
    wine_nvmlDeviceGetHandleByIndex,
    wine_nvmlDeviceGetHandleByPciBusId,
    wine_nvmlDeviceGetPciInfo,
    wine_nvmlDeviceGetPciInfo_v2,
    wine_nvmlDeviceGetNvLinkRemotePciInfo,
    wine_nvmlDeviceGetGridLicensableFeatures,
    wine_nvmlDeviceGetGridLicensableFeatures_v2,
    wine_nvmlDeviceGetGridLicensableFeatures_v3,
    wine_nvmlEventSetWait,
    wine_nvmlDeviceGetComputeRunningProcesses,
    wine_nvmlDeviceGetComputeRunningProcesses_v2,
    wine_nvmlDeviceGetGraphicsRunningProcesses,
    wine_nvmlDeviceGetGraphicsRunningProcesses_v2,
    wine_nvmlDeviceGetMPSComputeRunningProcesses,
    wine_nvmlDeviceGetMPSComputeRunningProcesses_v2,
    wine_nvmlVgpuInstanceGetLicenseInfo,
};
