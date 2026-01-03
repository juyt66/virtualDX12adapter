#include <stdarg.h>

#define __WINESRC__

#include "winternl.h"
#include "winbase.h"
#include "wine/unixlib.h"
#include "wine/debug.h"

#define NVML_LIB_EXPORT

#include "./nvml_private.h"

WINE_DEFAULT_DEBUG_CHANNEL(nvml);

#define NVML_CALL(func, params) WINE_UNIX_CALL(unix_ ## func, params)

const DECLDIR char* nvmlErrorString(nvmlReturn_t result)
{
    struct nvmlErrorString_params params = { result, NULL };

    TRACE("(%u)\n", result);

    return NVML_CALL(nvmlErrorString, &params)
        ? "Unknown Error"
        : params.errorString;
}

static const size_t export_table = sizeof(size_t);

nvmlReturn_t DECLDIR nvmlInternalGetExportTable(const size_t **ptr, const GUID *guid)
{
    FIXME("(%p, %s): stub\n", ptr, debugstr_guid(guid));

    *ptr = &export_table;

    return NVML_SUCCESS;
}

nvmlReturn_t DECLDIR nvmlInit_v2(void)
{
    nvmlReturn_t result;

    TRACE("()\n");

    return NVML_CALL(nvmlInit_v2, &result)
        ? NVML_ERROR_UNKNOWN
        : result;
}

nvmlReturn_t DECLDIR nvmlInitWithFlags(unsigned int flags)
{
    struct nvmlInitWithFlags_params params = { flags, 0 };

    TRACE("(%u)\n", flags);

    return NVML_CALL(nvmlInitWithFlags, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlShutdown(void)
{
    nvmlReturn_t result;

    TRACE("()\n");

    return NVML_CALL(nvmlShutdown, &result)
        ? NVML_ERROR_UNKNOWN
        : result;
}

nvmlReturn_t DECLDIR nvmlSystemGetDriverVersion(char *version, unsigned int length)
{
    struct nvmlSystemGetDriverVersion_params params = { version, length, 0 };

    TRACE("(%p, %u)\n", version, length);

    return NVML_CALL(nvmlSystemGetDriverVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetNVMLVersion(char *version, unsigned int length)
{
    struct nvmlSystemGetNVMLVersion_params params = { version, length, 0 };

    TRACE("(%p, %u)\n", version, length);

    return NVML_CALL(nvmlSystemGetNVMLVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetCudaDriverVersion(int *cudaDriverVersion)
{
    struct nvmlSystemGetCudaDriverVersion_params params = { cudaDriverVersion, 0 };

    TRACE("(%p)\n", cudaDriverVersion);

    return NVML_CALL(nvmlSystemGetCudaDriverVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetCudaDriverVersion_v2(int *cudaDriverVersion)
{
    struct nvmlSystemGetCudaDriverVersion_v2_params params = { cudaDriverVersion, 0 };

    TRACE("(%p)\n", cudaDriverVersion);

    return NVML_CALL(nvmlSystemGetCudaDriverVersion_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetProcessName(unsigned int pid, char *name, unsigned int length)
{
    struct nvmlSystemGetProcessName_params params = { pid, name, length, 0 };

    TRACE("(%u, %p, %u)\n", pid, name, length);

    return NVML_CALL(nvmlSystemGetProcessName, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetHicVersion(unsigned int *hwbcCount, nvmlHwbcEntry_t *hwbcEntries)
{
    struct nvmlSystemGetHicVersion_params params = { hwbcCount, hwbcEntries, 0 };

    TRACE("(%p, %p)\n", hwbcCount, hwbcEntries);

    return NVML_CALL(nvmlSystemGetHicVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetTopologyGpuSet(unsigned int cpuNumber, unsigned int *count, nvmlDevice_t *deviceArray)
{
    TRACE("(%u, %p, %p)\n", cpuNumber, count, deviceArray);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlSystemGetDriverBranch(nvmlSystemDriverBranchInfo_t *branchInfo, unsigned int length)
{
    struct nvmlSystemGetDriverBranch_params params = { branchInfo, length, 0 };

    TRACE("(%p, %u)\n", branchInfo, length);

    return NVML_CALL(nvmlSystemGetDriverBranch, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlUnitGetCount(unsigned int *unitCount)
{
    struct nvmlUnitGetCount_params params = { unitCount, 0 };

    TRACE("(%p)\n", unitCount);

    return NVML_CALL(nvmlUnitGetCount, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlUnitGetHandleByIndex(unsigned int index, nvmlUnit_t *unit)
{
    struct nvmlUnitGetHandleByIndex_params params = { index, unit, 0 };

    TRACE("(%u, %p)\n", index, unit);

    return NVML_CALL(nvmlUnitGetHandleByIndex, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlUnitGetUnitInfo(nvmlUnit_t unit, nvmlUnitInfo_t *info)
{
    struct nvmlUnitGetUnitInfo_params params = { unit, info, 0 };

    TRACE("(%p, %p)\n", unit, info);

    return NVML_CALL(nvmlUnitGetUnitInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlUnitGetLedState(nvmlUnit_t unit, nvmlLedState_t *state)
{
    struct nvmlUnitGetLedState_params params = { unit, state, 0 };

    TRACE("(%p, %p)\n", unit, state);

    return NVML_CALL(nvmlUnitGetLedState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlUnitGetPsuInfo(nvmlUnit_t unit, nvmlPSUInfo_t *psu)
{
    struct nvmlUnitGetPsuInfo_params params = { unit, psu, 0 };

    TRACE("(%p, %p)\n", unit, psu);

    return NVML_CALL(nvmlUnitGetPsuInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlUnitGetTemperature(nvmlUnit_t unit, unsigned int type, unsigned int *temp)
{
    struct nvmlUnitGetTemperature_params params = { unit, type, temp, 0 };

    TRACE("(%p, %u, %p)\n", unit, type, temp);

    return NVML_CALL(nvmlUnitGetTemperature, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlUnitGetFanSpeedInfo(nvmlUnit_t unit, nvmlUnitFanSpeeds_t *fanSpeeds)
{
    struct nvmlUnitGetFanSpeedInfo_params params = { unit, fanSpeeds, 0 };

    TRACE("(%p, %p)\n", unit, fanSpeeds);

    return NVML_CALL(nvmlUnitGetFanSpeedInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlUnitGetDevices(nvmlUnit_t unit, unsigned int *deviceCount, nvmlDevice_t *devices)
{
    struct nvmlUnitGetDevices_params params = { unit, deviceCount, devices, 0 };

    TRACE("(%p, %p, %p)\n", unit, deviceCount, devices);

    return NVML_CALL(nvmlUnitGetDevices, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCount_v2(unsigned int *deviceCount)
{
    struct nvmlDeviceGetCount_v2_params params = { deviceCount, 0 };

    TRACE("(%p)\n", deviceCount);

    return NVML_CALL(nvmlDeviceGetCount_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAttributes_v2(nvmlDevice_t device, nvmlDeviceAttributes_t *attributes)
{
    TRACE("(%p, %p)\n", device, attributes);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHandleByIndex_v2(unsigned int index, nvmlDevice_t *device)
{
    struct nvmlDeviceGetHandleByIndex_v2_params params = { index, device, 0 };

    TRACE("(%u, %p)\n", index, device);

    return NVML_CALL(nvmlDeviceGetHandleByIndex_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHandleBySerial(const char *serial, nvmlDevice_t *device)
{
    struct nvmlDeviceGetHandleBySerial_params params = { serial, device, 0 };

    TRACE("(%s, %p)\n", serial, device);

    return NVML_CALL(nvmlDeviceGetHandleBySerial, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHandleByUUID(const char *uuid, nvmlDevice_t *device)
{
    struct nvmlDeviceGetHandleByUUID_params params = { uuid, device, 0 };

    TRACE("(%s, %p)\n", uuid, device);

    return NVML_CALL(nvmlDeviceGetHandleByUUID, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHandleByUUIDV(const nvmlUUID_t *uuid, nvmlDevice_t *device)
{
    struct nvmlDeviceGetHandleByUUIDV_params params = { uuid, device, 0 };

    TRACE("(%p, %p)\n", uuid, device);

    return NVML_CALL(nvmlDeviceGetHandleByUUIDV, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHandleByPciBusId_v2(const char *pciBusId, nvmlDevice_t *device)
{
    struct nvmlDeviceGetHandleByPciBusId_v2_params params = { pciBusId, device, 0 };

    TRACE("(%s, %p)\n", pciBusId, device);

    return NVML_CALL(nvmlDeviceGetHandleByPciBusId_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetName(nvmlDevice_t device, char *name, unsigned int length)
{
    struct nvmlDeviceGetName_params params = { device, name, length, 0 };

    TRACE("(%p, %p, %u)\n", device, name, length);

    return NVML_CALL(nvmlDeviceGetName, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetBrand(nvmlDevice_t device, nvmlBrandType_t *type)
{
    struct nvmlDeviceGetBrand_params params = { device, type, 0 };

    TRACE("(%p, %p)\n", device, type);

    return NVML_CALL(nvmlDeviceGetBrand, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetIndex(nvmlDevice_t device, unsigned int *index)
{
    struct nvmlDeviceGetIndex_params params = { device, index, 0 };

    TRACE("(%p, %p)\n", device, index);

    return NVML_CALL(nvmlDeviceGetIndex, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSerial(nvmlDevice_t device, char *serial, unsigned int length)
{
    struct nvmlDeviceGetSerial_params params = { device, serial, length, 0 };

    TRACE("(%p, %p, %u)\n", device, serial, length);

    return NVML_CALL(nvmlDeviceGetSerial, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetModuleId(nvmlDevice_t device, unsigned int *moduleId)
{
    struct nvmlDeviceGetModuleId_params params = { device, moduleId, 0 };

    TRACE("(%p, %p)\n", device, moduleId);

    return NVML_CALL(nvmlDeviceGetModuleId, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetC2cModeInfoV(nvmlDevice_t device, nvmlC2cModeInfo_v1_t *c2cModeInfo)
{
    struct nvmlDeviceGetC2cModeInfoV_params params = { device, c2cModeInfo, 0 };

    TRACE("(%p, %p)\n", device, c2cModeInfo);

    return NVML_CALL(nvmlDeviceGetC2cModeInfoV, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMemoryAffinity(nvmlDevice_t device, unsigned int nodeSetSize, unsigned long *nodeSet, nvmlAffinityScope_t scope)
{
    TRACE("(%p, %u, %p, %u)\n", device, nodeSetSize, nodeSet, scope);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCpuAffinityWithinScope(nvmlDevice_t device, unsigned int cpuSetSize, unsigned long *cpuSet, nvmlAffinityScope_t scope)
{
    TRACE("(%p, %u, %p, %u)\n", device, cpuSetSize, cpuSet, scope);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCpuAffinity(nvmlDevice_t device, unsigned int cpuSetSize, unsigned long *cpuSet)
{
    TRACE("(%p, %u, %p)\n", device, cpuSetSize, cpuSet);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceSetCpuAffinity(nvmlDevice_t device)
{
    TRACE("(%p)\n", device);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceClearCpuAffinity(nvmlDevice_t device)
{
    TRACE("(%p)\n", device);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNumaNodeId(nvmlDevice_t device, unsigned int *node)
{
    struct nvmlDeviceGetNumaNodeId_params params = { device, node, 0 };

    TRACE("(%p, %p)\n", device, node);

    return NVML_CALL(nvmlDeviceGetNumaNodeId, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAddressingMode(nvmlDevice_t device, nvmlDeviceAddressingMode_t *mode)
{
    TRACE("(%p, %p)\n", device, mode);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetRepairStatus(nvmlDevice_t device, nvmlRepairStatus_t *repairStatus)
{
    struct nvmlDeviceGetRepairStatus_params params = { device, repairStatus, 0 };

    TRACE("(%p, %p)\n", device, repairStatus);

    return NVML_CALL(nvmlDeviceGetRepairStatus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetUnrepairableMemoryFlag_v1(nvmlDevice_t device, nvmlUnrepairableMemoryStatus_v1_t *unrepairableMemoryStatus)
{
    struct nvmlDeviceGetUnrepairableMemoryFlag_v1_params params = { device, unrepairableMemoryStatus, 0 };

    TRACE("(%p, %p)\n", device, unrepairableMemoryStatus);

    return NVML_CALL(nvmlDeviceGetUnrepairableMemoryFlag_v1, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetTopologyCommonAncestor(nvmlDevice_t device1, nvmlDevice_t device2, nvmlGpuTopologyLevel_t *pathInfo)
{
    TRACE("(%p, %p, %p)\n", device1, device2, pathInfo);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetTopologyNearestGpus(nvmlDevice_t device, nvmlGpuTopologyLevel_t level, unsigned int *count, nvmlDevice_t *deviceArray)
{
    TRACE("(%p, %u, %p, %p)\n", device, level, count, deviceArray);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetP2PStatus(nvmlDevice_t device1, nvmlDevice_t device2, nvmlGpuP2PCapsIndex_t p2pIndex, nvmlGpuP2PStatus_t *p2pStatus)
{
    struct nvmlDeviceGetP2PStatus_params params = { device1, device2, p2pIndex, p2pStatus, 0 };

    TRACE("(%p, %p, %u, %p)\n", device1, device2, p2pIndex, p2pStatus);

    return NVML_CALL(nvmlDeviceGetP2PStatus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetUUID(nvmlDevice_t device, char *uuid, unsigned int length)
{
    struct nvmlDeviceGetUUID_params params = { device, uuid, length, 0 };

    TRACE("(%p, %p, %u)\n", device, uuid, length);

    return NVML_CALL(nvmlDeviceGetUUID, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMinorNumber(nvmlDevice_t device, unsigned int *minorNumber)
{
    TRACE("(%p, %p)\n", device, minorNumber);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetBoardPartNumber(nvmlDevice_t device, char* partNumber, unsigned int length)
{
    struct nvmlDeviceGetBoardPartNumber_params params = { device, partNumber, length, 0 };

    TRACE("(%p, %p, %u)\n", device, partNumber, length);

    return NVML_CALL(nvmlDeviceGetBoardPartNumber, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetInforomVersion(nvmlDevice_t device, nvmlInforomObject_t object, char *version, unsigned int length)
{
    struct nvmlDeviceGetInforomVersion_params params = { device, object, version, length, 0 };

    TRACE("(%p, %u, %p, %u)\n", device, object, version, length);

    return NVML_CALL(nvmlDeviceGetInforomVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetInforomImageVersion(nvmlDevice_t device, char *version, unsigned int length)
{
    struct nvmlDeviceGetInforomImageVersion_params params = { device, version, length, 0 };

    TRACE("(%p, %p, %u)\n", device, version, length);

    return NVML_CALL(nvmlDeviceGetInforomImageVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetInforomConfigurationChecksum(nvmlDevice_t device, unsigned int *checksum)
{
    struct nvmlDeviceGetInforomConfigurationChecksum_params params = { device, checksum, 0 };

    TRACE("(%p, %p)\n", device, checksum);

    return NVML_CALL(nvmlDeviceGetInforomConfigurationChecksum, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceValidateInforom(nvmlDevice_t device)
{
    struct nvmlDeviceValidateInforom_params params = { device, 0 };

    TRACE("(%p)\n", device);

    return NVML_CALL(nvmlDeviceValidateInforom, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetLastBBXFlushTime(nvmlDevice_t device, unsigned long long *timestamp, unsigned long *durationUs)
{
    struct nvmlDeviceGetLastBBXFlushTime_params params = { device, timestamp, durationUs, 0 };

    TRACE("(%p, %p, %p)\n", device, timestamp, durationUs);

    return NVML_CALL(nvmlDeviceGetLastBBXFlushTime, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDisplayMode(nvmlDevice_t device, nvmlEnableState_t *display)
{
    struct nvmlDeviceGetDisplayMode_params params = { device, display, 0 };

    TRACE("(%p, %p)\n", device, display);

    return NVML_CALL(nvmlDeviceGetDisplayMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDisplayActive(nvmlDevice_t device, nvmlEnableState_t *isActive)
{
    struct nvmlDeviceGetDisplayActive_params params = { device, isActive, 0 };

    TRACE("(%p, %p)\n", device, isActive);

    return NVML_CALL(nvmlDeviceGetDisplayActive, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPersistenceMode(nvmlDevice_t device, nvmlEnableState_t *mode)
{
    TRACE("(%p, %p)\n", device, mode);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPciInfoExt(nvmlDevice_t device, nvmlPciInfoExt_t *pci)
{
    struct nvmlDeviceGetPciInfoExt_params params = { device, pci, 0 };

    TRACE("(%p, %p)\n", device, pci);

    return NVML_CALL(nvmlDeviceGetPciInfoExt, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPciInfo_v3(nvmlDevice_t device, nvmlPciInfo_t *pci)
{
    struct nvmlDeviceGetPciInfo_v3_params params = { device, pci, 0 };

    TRACE("(%p, %p)\n", device, pci);

    return NVML_CALL(nvmlDeviceGetPciInfo_v3, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMaxPcieLinkGeneration(nvmlDevice_t device, unsigned int *maxLinkGen)
{
    struct nvmlDeviceGetMaxPcieLinkGeneration_params params = { device, maxLinkGen, 0 };

    TRACE("(%p, %p)\n", device, maxLinkGen);

    return NVML_CALL(nvmlDeviceGetMaxPcieLinkGeneration, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuMaxPcieLinkGeneration(nvmlDevice_t device, unsigned int *maxLinkGenDevice)
{
    struct nvmlDeviceGetGpuMaxPcieLinkGeneration_params params = { device, maxLinkGenDevice, 0 };

    TRACE("(%p, %p)\n", device, maxLinkGenDevice);

    return NVML_CALL(nvmlDeviceGetGpuMaxPcieLinkGeneration, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMaxPcieLinkWidth(nvmlDevice_t device, unsigned int *maxLinkWidth)
{
    struct nvmlDeviceGetMaxPcieLinkWidth_params params = { device, maxLinkWidth, 0 };

    TRACE("(%p, %p)\n", device, maxLinkWidth);

    return NVML_CALL(nvmlDeviceGetMaxPcieLinkWidth, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCurrPcieLinkGeneration(nvmlDevice_t device, unsigned int *currLinkGen)
{
    struct nvmlDeviceGetCurrPcieLinkGeneration_params params = { device, currLinkGen, 0 };

    TRACE("(%p, %p)\n", device, currLinkGen);

    return NVML_CALL(nvmlDeviceGetCurrPcieLinkGeneration, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCurrPcieLinkWidth(nvmlDevice_t device, unsigned int *currLinkWidth)
{
    struct nvmlDeviceGetCurrPcieLinkWidth_params params = { device, currLinkWidth, 0 };

    TRACE("(%p, %p)\n", device, currLinkWidth);

    return NVML_CALL(nvmlDeviceGetCurrPcieLinkWidth, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPcieThroughput(nvmlDevice_t device, nvmlPcieUtilCounter_t counter, unsigned int *value)
{
    struct nvmlDeviceGetPcieThroughput_params params = { device, counter, value, 0 };

    TRACE("(%p, %u, %p)\n", device, counter, value);

    return NVML_CALL(nvmlDeviceGetPcieThroughput, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPcieReplayCounter(nvmlDevice_t device, unsigned int *value)
{
    struct nvmlDeviceGetPcieReplayCounter_params params = { device, value, 0 };

    TRACE("(%p, %p)\n", device, value);

    return NVML_CALL(nvmlDeviceGetPcieReplayCounter, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetClockInfo(nvmlDevice_t device, nvmlClockType_t type, unsigned int *clock)
{
    struct nvmlDeviceGetClockInfo_params params = { device, type, clock, 0 };

    TRACE("(%p, %u, %p)\n", device, type, clock);

    return NVML_CALL(nvmlDeviceGetClockInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMaxClockInfo(nvmlDevice_t device, nvmlClockType_t type, unsigned int *clock)
{
    struct nvmlDeviceGetMaxClockInfo_params params = { device, type, clock, 0 };

    TRACE("(%p, %u, %p)\n", device, type, clock);

    return NVML_CALL(nvmlDeviceGetMaxClockInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpcClkVfOffset(nvmlDevice_t device, int *offset)
{
    struct nvmlDeviceGetGpcClkVfOffset_params params = { device, offset, 0 };

    TRACE("(%p, %p)\n", device, offset);

    return NVML_CALL(nvmlDeviceGetGpcClkVfOffset, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetApplicationsClock(nvmlDevice_t device, nvmlClockType_t clockType, unsigned int *clockMHz)
{
    struct nvmlDeviceGetApplicationsClock_params params = { device, clockType, clockMHz, 0 };

    TRACE("(%p, %u, %p)\n", device, clockType, clockMHz);

    return NVML_CALL(nvmlDeviceGetApplicationsClock, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDefaultApplicationsClock(nvmlDevice_t device, nvmlClockType_t clockType, unsigned int *clockMHz)
{
    struct nvmlDeviceGetDefaultApplicationsClock_params params = { device, clockType, clockMHz, 0 };

    TRACE("(%p, %u, %p)\n", device, clockType, clockMHz);

    return NVML_CALL(nvmlDeviceGetDefaultApplicationsClock, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetClock(nvmlDevice_t device, nvmlClockType_t clockType, nvmlClockId_t clockId, unsigned int *clockMHz)
{
    struct nvmlDeviceGetClock_params params = { device, clockType, clockId, clockMHz, 0 };

    TRACE("(%p, %u, %u, %p)\n", device, clockType, clockId, clockMHz);

    return NVML_CALL(nvmlDeviceGetClock, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMaxCustomerBoostClock(nvmlDevice_t device, nvmlClockType_t clockType, unsigned int *clockMHz)
{
    struct nvmlDeviceGetMaxCustomerBoostClock_params params = { device, clockType, clockMHz, 0 };

    TRACE("(%p, %u, %p)\n", device, clockType, clockMHz);

    return NVML_CALL(nvmlDeviceGetMaxCustomerBoostClock, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSupportedMemoryClocks(nvmlDevice_t device, unsigned int *count, unsigned int *clocksMHz)
{
    struct nvmlDeviceGetSupportedMemoryClocks_params params = { device, count, clocksMHz, 0 };

    TRACE("(%p, %p, %p)\n", device, count, clocksMHz);

    return NVML_CALL(nvmlDeviceGetSupportedMemoryClocks, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSupportedGraphicsClocks(nvmlDevice_t device, unsigned int memoryClockMHz, unsigned int *count, unsigned int *clocksMHz)
{
    struct nvmlDeviceGetSupportedGraphicsClocks_params params = { device, memoryClockMHz, count, clocksMHz, 0 };

    TRACE("(%p, %u, %p, %p)\n", device, memoryClockMHz, count, clocksMHz);

    return NVML_CALL(nvmlDeviceGetSupportedGraphicsClocks, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAutoBoostedClocksEnabled(nvmlDevice_t device, nvmlEnableState_t *isEnabled, nvmlEnableState_t *defaultIsEnabled)
{
    struct nvmlDeviceGetAutoBoostedClocksEnabled_params params = { device, isEnabled, defaultIsEnabled, 0 };

    TRACE("(%p, %p, %p)\n", device, isEnabled, defaultIsEnabled);

    return NVML_CALL(nvmlDeviceGetAutoBoostedClocksEnabled, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetFanSpeed(nvmlDevice_t device, unsigned int *speed)
{
    struct nvmlDeviceGetFanSpeed_params params = { device, speed, 0 };

    TRACE("(%p, %p)\n", device, speed);

    return NVML_CALL(nvmlDeviceGetFanSpeed, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetFanSpeed_v2(nvmlDevice_t device, unsigned int fan, unsigned int * speed)
{
    struct nvmlDeviceGetFanSpeed_v2_params params = { device, fan, speed, 0 };

    TRACE("(%p, %u, %p)\n", device, fan, speed);

    return NVML_CALL(nvmlDeviceGetFanSpeed_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetFanSpeedRPM(nvmlDevice_t device, nvmlFanSpeedInfo_t *fanSpeed)
{
    struct nvmlDeviceGetFanSpeedRPM_params params = { device, fanSpeed, 0 };

    TRACE("(%p, %p)\n", device, fanSpeed);

    return NVML_CALL(nvmlDeviceGetFanSpeedRPM, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetTargetFanSpeed(nvmlDevice_t device, unsigned int fan, unsigned int *targetSpeed)
{
    struct nvmlDeviceGetTargetFanSpeed_params params = { device, fan, targetSpeed, 0 };

    TRACE("(%p, %u, %p)\n", device, fan, targetSpeed);

    return NVML_CALL(nvmlDeviceGetTargetFanSpeed, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMinMaxFanSpeed(nvmlDevice_t device, unsigned int * minSpeed, unsigned int * maxSpeed)
{
    struct nvmlDeviceGetMinMaxFanSpeed_params params = { device, minSpeed, maxSpeed, 0 };

    TRACE("(%p, %p, %p)\n", device, minSpeed, maxSpeed);

    return NVML_CALL(nvmlDeviceGetMinMaxFanSpeed, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetFanControlPolicy_v2(nvmlDevice_t device, unsigned int fan, nvmlFanControlPolicy_t *policy)
{
    struct nvmlDeviceGetFanControlPolicy_v2_params params = { device, fan, policy, 0 };

    TRACE("(%p, %u, %p)\n", device, fan, policy);

    return NVML_CALL(nvmlDeviceGetFanControlPolicy_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNumFans(nvmlDevice_t device, unsigned int *numFans)
{
    struct nvmlDeviceGetNumFans_params params = { device, numFans, 0 };

    TRACE("(%p, %p)\n", device, numFans);

    return NVML_CALL(nvmlDeviceGetNumFans, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetTemperature(nvmlDevice_t device, nvmlTemperatureSensors_t sensorType, unsigned int *temp)
{
    struct nvmlDeviceGetTemperature_params params = { device, sensorType, temp, 0 };

    TRACE("(%p, %u, %p)\n", device, sensorType, temp);

    return NVML_CALL(nvmlDeviceGetTemperature, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCoolerInfo(nvmlDevice_t device, nvmlCoolerInfo_t *coolerInfo)
{
    struct nvmlDeviceGetCoolerInfo_params params = { device, coolerInfo, 0 };

    TRACE("(%p, %p)\n", device, coolerInfo);

    return NVML_CALL(nvmlDeviceGetCoolerInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetTemperatureV(nvmlDevice_t device, nvmlTemperature_t *temperature)
{
    struct nvmlDeviceGetTemperatureV_params params = { device, temperature, 0 };

    TRACE("(%p, %p)\n", device, temperature);

    return NVML_CALL(nvmlDeviceGetTemperatureV, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetTemperatureThreshold(nvmlDevice_t device, nvmlTemperatureThresholds_t thresholdType, unsigned int *temp)
{
    struct nvmlDeviceGetTemperatureThreshold_params params = { device, thresholdType, temp, 0 };

    TRACE("(%p, %u, %p)\n", device, thresholdType, temp);

    return NVML_CALL(nvmlDeviceGetTemperatureThreshold, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMarginTemperature(nvmlDevice_t device, nvmlMarginTemperature_t *marginTempInfo)
{
    struct nvmlDeviceGetMarginTemperature_params params = { device, marginTempInfo, 0 };

    TRACE("(%p, %p)\n", device, marginTempInfo);

    return NVML_CALL(nvmlDeviceGetMarginTemperature, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetThermalSettings(nvmlDevice_t device, unsigned int sensorIndex, nvmlGpuThermalSettings_t *pThermalSettings)
{
    struct nvmlDeviceGetThermalSettings_params params = { device, sensorIndex, pThermalSettings, 0 };

    TRACE("(%p, %u, %p)\n", device, sensorIndex, pThermalSettings);

    return NVML_CALL(nvmlDeviceGetThermalSettings, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPerformanceState(nvmlDevice_t device, nvmlPstates_t *pState)
{
    struct nvmlDeviceGetPerformanceState_params params = { device, pState, 0 };

    TRACE("(%p, %p)\n", device, pState);

    return NVML_CALL(nvmlDeviceGetPerformanceState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCurrentClocksEventReasons(nvmlDevice_t device, unsigned long long *clocksEventReasons)
{
    struct nvmlDeviceGetCurrentClocksEventReasons_params params = { device, clocksEventReasons, 0 };

    TRACE("(%p, %p)\n", device, clocksEventReasons);

    return NVML_CALL(nvmlDeviceGetCurrentClocksEventReasons, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCurrentClocksThrottleReasons(nvmlDevice_t device, unsigned long long *clocksThrottleReasons)
{
    struct nvmlDeviceGetCurrentClocksThrottleReasons_params params = { device, clocksThrottleReasons, 0 };

    TRACE("(%p, %p)\n", device, clocksThrottleReasons);

    return NVML_CALL(nvmlDeviceGetCurrentClocksThrottleReasons, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSupportedClocksEventReasons(nvmlDevice_t device, unsigned long long *supportedClocksEventReasons)
{
    struct nvmlDeviceGetSupportedClocksEventReasons_params params = { device, supportedClocksEventReasons, 0 };

    TRACE("(%p, %p)\n", device, supportedClocksEventReasons);

    return NVML_CALL(nvmlDeviceGetSupportedClocksEventReasons, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSupportedClocksThrottleReasons(nvmlDevice_t device, unsigned long long *supportedClocksThrottleReasons)
{
    struct nvmlDeviceGetSupportedClocksThrottleReasons_params params = { device, supportedClocksThrottleReasons, 0 };

    TRACE("(%p, %p)\n", device, supportedClocksThrottleReasons);

    return NVML_CALL(nvmlDeviceGetSupportedClocksThrottleReasons, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPowerState(nvmlDevice_t device, nvmlPstates_t *pState)
{
    struct nvmlDeviceGetPowerState_params params = { device, pState, 0 };

    TRACE("(%p, %p)\n", device, pState);

    return NVML_CALL(nvmlDeviceGetPowerState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDynamicPstatesInfo(nvmlDevice_t device, nvmlGpuDynamicPstatesInfo_t *pDynamicPstatesInfo)
{
    struct nvmlDeviceGetDynamicPstatesInfo_params params = { device, pDynamicPstatesInfo, 0 };

    TRACE("(%p, %p)\n", device, pDynamicPstatesInfo);

    return NVML_CALL(nvmlDeviceGetDynamicPstatesInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMemClkVfOffset(nvmlDevice_t device, int *offset)
{
    struct nvmlDeviceGetMemClkVfOffset_params params = { device, offset, 0 };

    TRACE("(%p, %p)\n", device, offset);

    return NVML_CALL(nvmlDeviceGetMemClkVfOffset, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMinMaxClockOfPState(nvmlDevice_t device, nvmlClockType_t type, nvmlPstates_t pstate, unsigned int * minClockMHz, unsigned int * maxClockMHz)
{
    struct nvmlDeviceGetMinMaxClockOfPState_params params = { device, type, pstate, minClockMHz, maxClockMHz, 0 };

    TRACE("(%p, %u, %u, %p, %p)\n", device, type, pstate, minClockMHz, maxClockMHz);

    return NVML_CALL(nvmlDeviceGetMinMaxClockOfPState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSupportedPerformanceStates(nvmlDevice_t device, nvmlPstates_t *pstates, unsigned int size)
{
    struct nvmlDeviceGetSupportedPerformanceStates_params params = { device, pstates, size, 0 };

    TRACE("(%p, %p, %u)\n", device, pstates, size);

    return NVML_CALL(nvmlDeviceGetSupportedPerformanceStates, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpcClkMinMaxVfOffset(nvmlDevice_t device, int *minOffset, int *maxOffset)
{
    struct nvmlDeviceGetGpcClkMinMaxVfOffset_params params = { device, minOffset, maxOffset, 0 };

    TRACE("(%p, %p, %p)\n", device, minOffset, maxOffset);

    return NVML_CALL(nvmlDeviceGetGpcClkMinMaxVfOffset, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMemClkMinMaxVfOffset(nvmlDevice_t device, int *minOffset, int *maxOffset)
{
    struct nvmlDeviceGetMemClkMinMaxVfOffset_params params = { device, minOffset, maxOffset, 0 };

    TRACE("(%p, %p, %p)\n", device, minOffset, maxOffset);

    return NVML_CALL(nvmlDeviceGetMemClkMinMaxVfOffset, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetClockOffsets(nvmlDevice_t device, nvmlClockOffset_t *info)
{
    struct nvmlDeviceGetClockOffsets_params params = { device, info, 0 };

    TRACE("(%p, %p)\n", device, info);

    return NVML_CALL(nvmlDeviceGetClockOffsets, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetClockOffsets(nvmlDevice_t device, nvmlClockOffset_t *info)
{
    struct nvmlDeviceSetClockOffsets_params params = { device, info, 0 };

    TRACE("(%p, %p)\n", device, info);

    return NVML_CALL(nvmlDeviceSetClockOffsets, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPerformanceModes(nvmlDevice_t device, nvmlDevicePerfModes_t *perfModes)
{
    struct nvmlDeviceGetPerformanceModes_params params = { device, perfModes, 0 };

    TRACE("(%p, %p)\n", device, perfModes);

    return NVML_CALL(nvmlDeviceGetPerformanceModes, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCurrentClockFreqs(nvmlDevice_t device, nvmlDeviceCurrentClockFreqs_t *currentClockFreqs)
{
    struct nvmlDeviceGetCurrentClockFreqs_params params = { device, currentClockFreqs, 0 };

    TRACE("(%p, %p)\n", device, currentClockFreqs);

    return NVML_CALL(nvmlDeviceGetCurrentClockFreqs, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPowerManagementMode(nvmlDevice_t device, nvmlEnableState_t *mode)
{
    struct nvmlDeviceGetPowerManagementMode_params params = { device, mode, 0 };

    TRACE("(%p, %p)\n", device, mode);

    return NVML_CALL(nvmlDeviceGetPowerManagementMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPowerManagementLimit(nvmlDevice_t device, unsigned int *limit)
{
    struct nvmlDeviceGetPowerManagementLimit_params params = { device, limit, 0 };

    TRACE("(%p, %p)\n", device, limit);

    return NVML_CALL(nvmlDeviceGetPowerManagementLimit, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPowerManagementLimitConstraints(nvmlDevice_t device, unsigned int *minLimit, unsigned int *maxLimit)
{
    struct nvmlDeviceGetPowerManagementLimitConstraints_params params = { device, minLimit, maxLimit, 0 };

    TRACE("(%p, %p, %p)\n", device, minLimit, maxLimit);

    return NVML_CALL(nvmlDeviceGetPowerManagementLimitConstraints, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPowerManagementDefaultLimit(nvmlDevice_t device, unsigned int *defaultLimit)
{
    struct nvmlDeviceGetPowerManagementDefaultLimit_params params = { device, defaultLimit, 0 };

    TRACE("(%p, %p)\n", device, defaultLimit);

    return NVML_CALL(nvmlDeviceGetPowerManagementDefaultLimit, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPowerUsage(nvmlDevice_t device, unsigned int *power)
{
    struct nvmlDeviceGetPowerUsage_params params = { device, power, 0 };

    TRACE("(%p, %p)\n", device, power);

    return NVML_CALL(nvmlDeviceGetPowerUsage, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPowerMizerMode_v1(nvmlDevice_t device, nvmlDevicePowerMizerModes_v1_t *powerMizerMode)
{
    struct nvmlDeviceGetPowerMizerMode_v1_params params = { device, powerMizerMode, 0 };

    TRACE("(%p, %p)\n", device, powerMizerMode);

    return NVML_CALL(nvmlDeviceGetPowerMizerMode_v1, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetPowerMizerMode_v1(nvmlDevice_t device, nvmlDevicePowerMizerModes_v1_t *powerMizerMode)
{
    struct nvmlDeviceSetPowerMizerMode_v1_params params = { device, powerMizerMode, 0 };

    TRACE("(%p, %p)\n", device, powerMizerMode);

    return NVML_CALL(nvmlDeviceSetPowerMizerMode_v1, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetTotalEnergyConsumption(nvmlDevice_t device, unsigned long long *energy)
{
    struct nvmlDeviceGetTotalEnergyConsumption_params params = { device, energy, 0 };

    TRACE("(%p, %p)\n", device, energy);

    return NVML_CALL(nvmlDeviceGetTotalEnergyConsumption, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetEnforcedPowerLimit(nvmlDevice_t device, unsigned int *limit)
{
    struct nvmlDeviceGetEnforcedPowerLimit_params params = { device, limit, 0 };

    TRACE("(%p, %p)\n", device, limit);

    return NVML_CALL(nvmlDeviceGetEnforcedPowerLimit, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuOperationMode(nvmlDevice_t device, nvmlGpuOperationMode_t *current, nvmlGpuOperationMode_t *pending)
{
    struct nvmlDeviceGetGpuOperationMode_params params = { device, current, pending, 0 };

    TRACE("(%p, %p, %p)\n", device, current, pending);

    return NVML_CALL(nvmlDeviceGetGpuOperationMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMemoryInfo(nvmlDevice_t device, nvmlMemory_t *memory)
{
    struct nvmlDeviceGetMemoryInfo_params params = { device, memory, 0 };

    TRACE("(%p, %p)\n", device, memory);

    return NVML_CALL(nvmlDeviceGetMemoryInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMemoryInfo_v2(nvmlDevice_t device, nvmlMemory_v2_t *memory)
{
    struct nvmlDeviceGetMemoryInfo_v2_params params = { device, memory, 0 };

    TRACE("(%p, %p)\n", device, memory);

    return NVML_CALL(nvmlDeviceGetMemoryInfo_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetComputeMode(nvmlDevice_t device, nvmlComputeMode_t *mode)
{
    struct nvmlDeviceGetComputeMode_params params = { device, mode, 0 };

    TRACE("(%p, %p)\n", device, mode);

    return NVML_CALL(nvmlDeviceGetComputeMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCudaComputeCapability(nvmlDevice_t device, int *major, int *minor)
{
    struct nvmlDeviceGetCudaComputeCapability_params params = { device, major, minor, 0 };

    TRACE("(%p, %p, %p)\n", device, major, minor);

    return NVML_CALL(nvmlDeviceGetCudaComputeCapability, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDramEncryptionMode(nvmlDevice_t device, nvmlDramEncryptionInfo_t *current, nvmlDramEncryptionInfo_t *pending)
{
    struct nvmlDeviceGetDramEncryptionMode_params params = { device, current, pending, 0 };

    TRACE("(%p, %p, %p)\n", device, current, pending);

    return NVML_CALL(nvmlDeviceGetDramEncryptionMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetDramEncryptionMode(nvmlDevice_t device, const nvmlDramEncryptionInfo_t *dramEncryption)
{
    struct nvmlDeviceSetDramEncryptionMode_params params = { device, dramEncryption, 0 };

    TRACE("(%p, %p)\n", device, dramEncryption);

    return NVML_CALL(nvmlDeviceSetDramEncryptionMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetEccMode(nvmlDevice_t device, nvmlEnableState_t *current, nvmlEnableState_t *pending)
{
    struct nvmlDeviceGetEccMode_params params = { device, current, pending, 0 };

    TRACE("(%p, %p, %p)\n", device, current, pending);

    return NVML_CALL(nvmlDeviceGetEccMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDefaultEccMode(nvmlDevice_t device, nvmlEnableState_t *defaultMode)
{
    struct nvmlDeviceGetDefaultEccMode_params params = { device, defaultMode, 0 };

    TRACE("(%p, %p)\n", device, defaultMode);

    return NVML_CALL(nvmlDeviceGetDefaultEccMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetBoardId(nvmlDevice_t device, unsigned int *boardId)
{
    struct nvmlDeviceGetBoardId_params params = { device, boardId, 0 };

    TRACE("(%p, %p)\n", device, boardId);

    return NVML_CALL(nvmlDeviceGetBoardId, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMultiGpuBoard(nvmlDevice_t device, unsigned int *multiGpuBool)
{
    struct nvmlDeviceGetMultiGpuBoard_params params = { device, multiGpuBool, 0 };

    TRACE("(%p, %p)\n", device, multiGpuBool);

    return NVML_CALL(nvmlDeviceGetMultiGpuBoard, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetTotalEccErrors(nvmlDevice_t device, nvmlMemoryErrorType_t errorType, nvmlEccCounterType_t counterType, unsigned long long *eccCounts)
{
    struct nvmlDeviceGetTotalEccErrors_params params = { device, errorType, counterType, eccCounts, 0 };

    TRACE("(%p, %u, %u, %p)\n", device, errorType, counterType, eccCounts);

    return NVML_CALL(nvmlDeviceGetTotalEccErrors, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDetailedEccErrors(nvmlDevice_t device, nvmlMemoryErrorType_t errorType, nvmlEccCounterType_t counterType, nvmlEccErrorCounts_t *eccCounts)
{
    struct nvmlDeviceGetDetailedEccErrors_params params = { device, errorType, counterType, eccCounts, 0 };

    TRACE("(%p, %u, %u, %p)\n", device, errorType, counterType, eccCounts);

    return NVML_CALL(nvmlDeviceGetDetailedEccErrors, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMemoryErrorCounter(nvmlDevice_t device, nvmlMemoryErrorType_t errorType, nvmlEccCounterType_t counterType, nvmlMemoryLocation_t locationType, unsigned long long *count)
{
    struct nvmlDeviceGetMemoryErrorCounter_params params = { device, errorType, counterType, locationType, count, 0 };

    TRACE("(%p, %u, %u, %u, %p)\n", device, errorType, counterType, locationType, count);

    return NVML_CALL(nvmlDeviceGetMemoryErrorCounter, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetUtilizationRates(nvmlDevice_t device, nvmlUtilization_t *utilization)
{
    struct nvmlDeviceGetUtilizationRates_params params = { device, utilization, 0 };

    TRACE("(%p, %p)\n", device, utilization);

    return NVML_CALL(nvmlDeviceGetUtilizationRates, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetEncoderUtilization(nvmlDevice_t device, unsigned int *utilization, unsigned int *samplingPeriodUs)
{
    struct nvmlDeviceGetEncoderUtilization_params params = { device, utilization, samplingPeriodUs, 0 };

    TRACE("(%p, %p, %p)\n", device, utilization, samplingPeriodUs);

    return NVML_CALL(nvmlDeviceGetEncoderUtilization, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetEncoderCapacity(nvmlDevice_t device, nvmlEncoderType_t encoderQueryType, unsigned int *encoderCapacity)
{
    struct nvmlDeviceGetEncoderCapacity_params params = { device, encoderQueryType, encoderCapacity, 0 };

    TRACE("(%p, %u, %p)\n", device, encoderQueryType, encoderCapacity);

    return NVML_CALL(nvmlDeviceGetEncoderCapacity, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetEncoderStats(nvmlDevice_t device, unsigned int *sessionCount, unsigned int *averageFps, unsigned int *averageLatency)
{
    struct nvmlDeviceGetEncoderStats_params params = { device, sessionCount, averageFps, averageLatency, 0 };

    TRACE("(%p, %p, %p, %p)\n", device, sessionCount, averageFps, averageLatency);

    return NVML_CALL(nvmlDeviceGetEncoderStats, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetEncoderSessions(nvmlDevice_t device, unsigned int *sessionCount, nvmlEncoderSessionInfo_t *sessionInfos)
{
    struct nvmlDeviceGetEncoderSessions_params params = { device, sessionCount, sessionInfos, 0 };

    TRACE("(%p, %p, %p)\n", device, sessionCount, sessionInfos);

    return NVML_CALL(nvmlDeviceGetEncoderSessions, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDecoderUtilization(nvmlDevice_t device, unsigned int *utilization, unsigned int *samplingPeriodUs)
{
    struct nvmlDeviceGetDecoderUtilization_params params = { device, utilization, samplingPeriodUs, 0 };

    TRACE("(%p, %p, %p)\n", device, utilization, samplingPeriodUs);

    return NVML_CALL(nvmlDeviceGetDecoderUtilization, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetJpgUtilization(nvmlDevice_t device, unsigned int *utilization, unsigned int *samplingPeriodUs)
{
    struct nvmlDeviceGetJpgUtilization_params params = { device, utilization, samplingPeriodUs, 0 };

    TRACE("(%p, %p, %p)\n", device, utilization, samplingPeriodUs);

    return NVML_CALL(nvmlDeviceGetJpgUtilization, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetOfaUtilization(nvmlDevice_t device, unsigned int *utilization, unsigned int *samplingPeriodUs)
{
    struct nvmlDeviceGetOfaUtilization_params params = { device, utilization, samplingPeriodUs, 0 };

    TRACE("(%p, %p, %p)\n", device, utilization, samplingPeriodUs);

    return NVML_CALL(nvmlDeviceGetOfaUtilization, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetFBCStats(nvmlDevice_t device, nvmlFBCStats_t *fbcStats)
{
    struct nvmlDeviceGetFBCStats_params params = { device, fbcStats, 0 };

    TRACE("(%p, %p)\n", device, fbcStats);

    return NVML_CALL(nvmlDeviceGetFBCStats, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetFBCSessions(nvmlDevice_t device, unsigned int *sessionCount, nvmlFBCSessionInfo_t *sessionInfo)
{
    struct nvmlDeviceGetFBCSessions_params params = { device, sessionCount, sessionInfo, 0 };

    TRACE("(%p, %p, %p)\n", device, sessionCount, sessionInfo);

    return NVML_CALL(nvmlDeviceGetFBCSessions, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDriverModel_v2(nvmlDevice_t device, nvmlDriverModel_t *current, nvmlDriverModel_t *pending)
{
    nvmlReturn_t result;
    unsigned int index;

    TRACE("(%p, %p, %p)\n", device, current, pending);

    if (!current && !pending) return NVML_ERROR_INVALID_ARGUMENT;

    /* validate device */
    result = nvmlDeviceGetIndex(device, &index);

    if (result == NVML_SUCCESS)
    {
        if (current) *current = NVML_DRIVER_WDDM;
        if (pending) *pending = NVML_DRIVER_WDDM;
    }

    return result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVbiosVersion(nvmlDevice_t device, char *version, unsigned int length)
{
    struct nvmlDeviceGetVbiosVersion_params params = { device, version, length, 0 };

    TRACE("(%p, %p, %u)\n", device, version, length);

    return NVML_CALL(nvmlDeviceGetVbiosVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetBridgeChipInfo(nvmlDevice_t device, nvmlBridgeChipHierarchy_t *bridgeHierarchy)
{
    struct nvmlDeviceGetBridgeChipInfo_params params = { device, bridgeHierarchy, 0 };

    TRACE("(%p, %p)\n", device, bridgeHierarchy);

    return NVML_CALL(nvmlDeviceGetBridgeChipInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetComputeRunningProcesses_v3(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_t *infos)
{
    struct nvmlDeviceGetComputeRunningProcesses_v3_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetComputeRunningProcesses_v3, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGraphicsRunningProcesses_v3(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_t *infos)
{
    struct nvmlDeviceGetGraphicsRunningProcesses_v3_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetGraphicsRunningProcesses_v3, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMPSComputeRunningProcesses_v3(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_t *infos)
{
    struct nvmlDeviceGetMPSComputeRunningProcesses_v3_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetMPSComputeRunningProcesses_v3, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetRunningProcessDetailList(nvmlDevice_t device, nvmlProcessDetailList_t *plist)
{
    struct nvmlDeviceGetRunningProcessDetailList_params params = { device, plist, 0 };

    TRACE("(%p, %p)\n", device, plist);

    return NVML_CALL(nvmlDeviceGetRunningProcessDetailList, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceOnSameBoard(nvmlDevice_t device1, nvmlDevice_t device2, int *onSameBoard)
{
    struct nvmlDeviceOnSameBoard_params params = { device1, device2, onSameBoard, 0 };

    TRACE("(%p, %p, %p)\n", device1, device2, onSameBoard);

    return NVML_CALL(nvmlDeviceOnSameBoard, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAPIRestriction(nvmlDevice_t device, nvmlRestrictedAPI_t apiType, nvmlEnableState_t *isRestricted)
{
    struct nvmlDeviceGetAPIRestriction_params params = { device, apiType, isRestricted, 0 };

    TRACE("(%p, %u, %p)\n", device, apiType, isRestricted);

    return NVML_CALL(nvmlDeviceGetAPIRestriction, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSamples(nvmlDevice_t device, nvmlSamplingType_t type, unsigned long long lastSeenTimeStamp, nvmlValueType_t *sampleValType, unsigned int *sampleCount, nvmlSample_t *samples)
{
    struct nvmlDeviceGetSamples_params params = { device, type, lastSeenTimeStamp, sampleValType, sampleCount, samples, 0 };

    TRACE("(%p, %u, %llu, %p, %p, %p)\n", device, type, lastSeenTimeStamp, sampleValType, sampleCount, samples);

    return NVML_CALL(nvmlDeviceGetSamples, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetBAR1MemoryInfo(nvmlDevice_t device, nvmlBAR1Memory_t *bar1Memory)
{
    struct nvmlDeviceGetBAR1MemoryInfo_params params = { device, bar1Memory, 0 };

    TRACE("(%p, %p)\n", device, bar1Memory);

    return NVML_CALL(nvmlDeviceGetBAR1MemoryInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetViolationStatus(nvmlDevice_t device, nvmlPerfPolicyType_t perfPolicyType, nvmlViolationTime_t *violTime)
{
    struct nvmlDeviceGetViolationStatus_params params = { device, perfPolicyType, violTime, 0 };

    TRACE("(%p, %u, %p)\n", device, perfPolicyType, violTime);

    return NVML_CALL(nvmlDeviceGetViolationStatus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetIrqNum(nvmlDevice_t device, unsigned int *irqNum)
{
    struct nvmlDeviceGetIrqNum_params params = { device, irqNum, 0 };

    TRACE("(%p, %p)\n", device, irqNum);

    return NVML_CALL(nvmlDeviceGetIrqNum, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNumGpuCores(nvmlDevice_t device, unsigned int *numCores)
{
    struct nvmlDeviceGetNumGpuCores_params params = { device, numCores, 0 };

    TRACE("(%p, %p)\n", device, numCores);

    return NVML_CALL(nvmlDeviceGetNumGpuCores, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPowerSource(nvmlDevice_t device, nvmlPowerSource_t *powerSource)
{
    struct nvmlDeviceGetPowerSource_params params = { device, powerSource, 0 };

    TRACE("(%p, %p)\n", device, powerSource);

    return NVML_CALL(nvmlDeviceGetPowerSource, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMemoryBusWidth(nvmlDevice_t device, unsigned int *busWidth)
{
    struct nvmlDeviceGetMemoryBusWidth_params params = { device, busWidth, 0 };

    TRACE("(%p, %p)\n", device, busWidth);

    return NVML_CALL(nvmlDeviceGetMemoryBusWidth, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPcieLinkMaxSpeed(nvmlDevice_t device, unsigned int *maxSpeed)
{
    struct nvmlDeviceGetPcieLinkMaxSpeed_params params = { device, maxSpeed, 0 };

    TRACE("(%p, %p)\n", device, maxSpeed);

    return NVML_CALL(nvmlDeviceGetPcieLinkMaxSpeed, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPcieSpeed(nvmlDevice_t device, unsigned int *pcieSpeed)
{
    struct nvmlDeviceGetPcieSpeed_params params = { device, pcieSpeed, 0 };

    TRACE("(%p, %p)\n", device, pcieSpeed);

    return NVML_CALL(nvmlDeviceGetPcieSpeed, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAdaptiveClockInfoStatus(nvmlDevice_t device, unsigned int *adaptiveClockStatus)
{
    struct nvmlDeviceGetAdaptiveClockInfoStatus_params params = { device, adaptiveClockStatus, 0 };

    TRACE("(%p, %p)\n", device, adaptiveClockStatus);

    return NVML_CALL(nvmlDeviceGetAdaptiveClockInfoStatus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetBusType(nvmlDevice_t device, nvmlBusType_t *type)
{
    struct nvmlDeviceGetBusType_params params = { device, type, 0 };

    TRACE("(%p, %p)\n", device, type);

    return NVML_CALL(nvmlDeviceGetBusType, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuFabricInfo(nvmlDevice_t device, nvmlGpuFabricInfo_t *gpuFabricInfo)
{
    struct nvmlDeviceGetGpuFabricInfo_params params = { device, gpuFabricInfo, 0 };

    TRACE("(%p, %p)\n", device, gpuFabricInfo);

    return NVML_CALL(nvmlDeviceGetGpuFabricInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuFabricInfoV(nvmlDevice_t device, nvmlGpuFabricInfoV_t *gpuFabricInfo)
{
    struct nvmlDeviceGetGpuFabricInfoV_params params = { device, gpuFabricInfo, 0 };

    TRACE("(%p, %p)\n", device, gpuFabricInfo);

    return NVML_CALL(nvmlDeviceGetGpuFabricInfoV, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetConfComputeCapabilities(nvmlConfComputeSystemCaps_t *capabilities)
{
    struct nvmlSystemGetConfComputeCapabilities_params params = { capabilities, 0 };

    TRACE("(%p)\n", capabilities);

    return NVML_CALL(nvmlSystemGetConfComputeCapabilities, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetConfComputeState(nvmlConfComputeSystemState_t *state)
{
    struct nvmlSystemGetConfComputeState_params params = { state, 0 };

    TRACE("(%p)\n", state);

    return NVML_CALL(nvmlSystemGetConfComputeState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetConfComputeMemSizeInfo(nvmlDevice_t device, nvmlConfComputeMemSizeInfo_t *memInfo)
{
    struct nvmlDeviceGetConfComputeMemSizeInfo_params params = { device, memInfo, 0 };

    TRACE("(%p, %p)\n", device, memInfo);

    return NVML_CALL(nvmlDeviceGetConfComputeMemSizeInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetConfComputeGpusReadyState(unsigned int *isAcceptingWork)
{
    struct nvmlSystemGetConfComputeGpusReadyState_params params = { isAcceptingWork, 0 };

    TRACE("(%p)\n", isAcceptingWork);

    return NVML_CALL(nvmlSystemGetConfComputeGpusReadyState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetConfComputeProtectedMemoryUsage(nvmlDevice_t device, nvmlMemory_t *memory)
{
    struct nvmlDeviceGetConfComputeProtectedMemoryUsage_params params = { device, memory, 0 };

    TRACE("(%p, %p)\n", device, memory);

    return NVML_CALL(nvmlDeviceGetConfComputeProtectedMemoryUsage, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetConfComputeGpuCertificate(nvmlDevice_t device, nvmlConfComputeGpuCertificate_t *gpuCert)
{
    struct nvmlDeviceGetConfComputeGpuCertificate_params params = { device, gpuCert, 0 };

    TRACE("(%p, %p)\n", device, gpuCert);

    return NVML_CALL(nvmlDeviceGetConfComputeGpuCertificate, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetConfComputeGpuAttestationReport(nvmlDevice_t device, nvmlConfComputeGpuAttestationReport_t *gpuAtstReport)
{
    struct nvmlDeviceGetConfComputeGpuAttestationReport_params params = { device, gpuAtstReport, 0 };

    TRACE("(%p, %p)\n", device, gpuAtstReport);

    return NVML_CALL(nvmlDeviceGetConfComputeGpuAttestationReport, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetConfComputeKeyRotationThresholdInfo(nvmlConfComputeGetKeyRotationThresholdInfo_t *pKeyRotationThrInfo)
{
    struct nvmlSystemGetConfComputeKeyRotationThresholdInfo_params params = { pKeyRotationThrInfo, 0 };

    TRACE("(%p)\n", pKeyRotationThrInfo);

    return NVML_CALL(nvmlSystemGetConfComputeKeyRotationThresholdInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetConfComputeUnprotectedMemSize(nvmlDevice_t device, unsigned long long sizeKiB)
{
    struct nvmlDeviceSetConfComputeUnprotectedMemSize_params params = { device, sizeKiB, 0 };

    TRACE("(%p, %llu)\n", device, sizeKiB);

    return NVML_CALL(nvmlDeviceSetConfComputeUnprotectedMemSize, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemSetConfComputeGpusReadyState(unsigned int isAcceptingWork)
{
    struct nvmlSystemSetConfComputeGpusReadyState_params params = { isAcceptingWork, 0 };

    TRACE("(%u)\n", isAcceptingWork);

    return NVML_CALL(nvmlSystemSetConfComputeGpusReadyState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemSetConfComputeKeyRotationThresholdInfo(nvmlConfComputeSetKeyRotationThresholdInfo_t *pKeyRotationThrInfo)
{
    struct nvmlSystemSetConfComputeKeyRotationThresholdInfo_params params = { pKeyRotationThrInfo, 0 };

    TRACE("(%p)\n", pKeyRotationThrInfo);

    return NVML_CALL(nvmlSystemSetConfComputeKeyRotationThresholdInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetConfComputeSettings(nvmlSystemConfComputeSettings_t *settings)
{
    struct nvmlSystemGetConfComputeSettings_params params = { settings, 0 };

    TRACE("(%p)\n", settings);

    return NVML_CALL(nvmlSystemGetConfComputeSettings, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGspFirmwareVersion(nvmlDevice_t device, char *version)
{
    struct nvmlDeviceGetGspFirmwareVersion_params params = { device, version, 0 };

    TRACE("(%p, %p)\n", device, version);

    return NVML_CALL(nvmlDeviceGetGspFirmwareVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGspFirmwareMode(nvmlDevice_t device, unsigned int *isEnabled, unsigned int *defaultMode)
{
    struct nvmlDeviceGetGspFirmwareMode_params params = { device, isEnabled, defaultMode, 0 };

    TRACE("(%p, %p, %p)\n", device, isEnabled, defaultMode);

    return NVML_CALL(nvmlDeviceGetGspFirmwareMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSramEccErrorStatus(nvmlDevice_t device, nvmlEccSramErrorStatus_t *status)
{
    struct nvmlDeviceGetSramEccErrorStatus_params params = { device, status, 0 };

    TRACE("(%p, %p)\n", device, status);

    return NVML_CALL(nvmlDeviceGetSramEccErrorStatus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetPowerManagementLimit_v2(nvmlDevice_t device, nvmlPowerValue_v2_t *powerValue)
{
    struct nvmlDeviceSetPowerManagementLimit_v2_params params = { device, powerValue, 0 };

    TRACE("(%p, %p)\n", device, powerValue);

    return NVML_CALL(nvmlDeviceSetPowerManagementLimit_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAccountingMode(nvmlDevice_t device, nvmlEnableState_t *mode)
{
    struct nvmlDeviceGetAccountingMode_params params = { device, mode, 0 };

    TRACE("(%p, %p)\n", device, mode);

    return NVML_CALL(nvmlDeviceGetAccountingMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAccountingStats(nvmlDevice_t device, unsigned int pid, nvmlAccountingStats_t *stats)
{
    struct nvmlDeviceGetAccountingStats_params params = { device, pid, stats, 0 };

    TRACE("(%p, %u, %p)\n", device, pid, stats);

    return NVML_CALL(nvmlDeviceGetAccountingStats, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAccountingPids(nvmlDevice_t device, unsigned int *count, unsigned int *pids)
{
    struct nvmlDeviceGetAccountingPids_params params = { device, count, pids, 0 };

    TRACE("(%p, %p, %p)\n", device, count, pids);

    return NVML_CALL(nvmlDeviceGetAccountingPids, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAccountingBufferSize(nvmlDevice_t device, unsigned int *bufferSize)
{
    struct nvmlDeviceGetAccountingBufferSize_params params = { device, bufferSize, 0 };

    TRACE("(%p, %p)\n", device, bufferSize);

    return NVML_CALL(nvmlDeviceGetAccountingBufferSize, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetRetiredPages(nvmlDevice_t device, nvmlPageRetirementCause_t cause, unsigned int *pageCount, unsigned long long *addresses)
{
    struct nvmlDeviceGetRetiredPages_params params = { device, cause, pageCount, addresses, 0 };

    TRACE("(%p, %u, %p, %p)\n", device, cause, pageCount, addresses);

    return NVML_CALL(nvmlDeviceGetRetiredPages, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetRetiredPages_v2(nvmlDevice_t device, nvmlPageRetirementCause_t cause, unsigned int *pageCount, unsigned long long *addresses, unsigned long long *timestamps)
{
    struct nvmlDeviceGetRetiredPages_v2_params params = { device, cause, pageCount, addresses, timestamps, 0 };

    TRACE("(%p, %u, %p, %p, %p)\n", device, cause, pageCount, addresses, timestamps);

    return NVML_CALL(nvmlDeviceGetRetiredPages_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetRetiredPagesPendingStatus(nvmlDevice_t device, nvmlEnableState_t *isPending)
{
    struct nvmlDeviceGetRetiredPagesPendingStatus_params params = { device, isPending, 0 };

    TRACE("(%p, %p)\n", device, isPending);

    return NVML_CALL(nvmlDeviceGetRetiredPagesPendingStatus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetRemappedRows(nvmlDevice_t device, unsigned int *corrRows, unsigned int *uncRows, unsigned int *isPending, unsigned int *failureOccurred)
{
    struct nvmlDeviceGetRemappedRows_params params = { device, corrRows, uncRows, isPending, failureOccurred, 0 };

    TRACE("(%p, %p, %p, %p, %p)\n", device, corrRows, uncRows, isPending, failureOccurred);

    return NVML_CALL(nvmlDeviceGetRemappedRows, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetRowRemapperHistogram(nvmlDevice_t device, nvmlRowRemapperHistogramValues_t *values)
{
    struct nvmlDeviceGetRowRemapperHistogram_params params = { device, values, 0 };

    TRACE("(%p, %p)\n", device, values);

    return NVML_CALL(nvmlDeviceGetRowRemapperHistogram, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetArchitecture(nvmlDevice_t device, nvmlDeviceArchitecture_t *arch)
{
    struct nvmlDeviceGetArchitecture_params params = { device, arch, 0 };

    TRACE("(%p, %p)\n", device, arch);

    return NVML_CALL(nvmlDeviceGetArchitecture, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetClkMonStatus(nvmlDevice_t device, nvmlClkMonStatus_t *status)
{
    TRACE("(%p, %p)\n", device, status);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceGetProcessUtilization(nvmlDevice_t device, nvmlProcessUtilizationSample_t *utilization, unsigned int *processSamplesCount, unsigned long long lastSeenTimeStamp)
{
    struct nvmlDeviceGetProcessUtilization_params params = { device, utilization, processSamplesCount, lastSeenTimeStamp, 0 };

    TRACE("(%p, %p, %p, %llu)\n", device, utilization, processSamplesCount, lastSeenTimeStamp);

    return NVML_CALL(nvmlDeviceGetProcessUtilization, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetProcessesUtilizationInfo(nvmlDevice_t device, nvmlProcessesUtilizationInfo_t *procesesUtilInfo)
{
    struct nvmlDeviceGetProcessesUtilizationInfo_params params = { device, procesesUtilInfo, 0 };

    TRACE("(%p, %p)\n", device, procesesUtilInfo);

    return NVML_CALL(nvmlDeviceGetProcessesUtilizationInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPlatformInfo(nvmlDevice_t device, nvmlPlatformInfo_t *platformInfo)
{
    struct nvmlDeviceGetPlatformInfo_params params = { device, platformInfo, 0 };

    TRACE("(%p, %p)\n", device, platformInfo);

    return NVML_CALL(nvmlDeviceGetPlatformInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPdi(nvmlDevice_t device, nvmlPdi_t *pdi)
{
    struct nvmlDeviceGetPdi_params params = { device, pdi, 0 };

    TRACE("(%p, %p)\n", device, pdi);

    return NVML_CALL(nvmlDeviceGetPdi, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetHostname_v1(nvmlDevice_t device, nvmlHostname_v1_t *hostname)
{
    TRACE("(%p, %p)\n", device, hostname);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHostname_v1(nvmlDevice_t device, nvmlHostname_v1_t *hostname)
{
    TRACE("(%p, %p)\n", device, hostname);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlUnitSetLedState(nvmlUnit_t unit, nvmlLedColor_t color)
{
    TRACE("(%p, %u)\n", unit, color);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetPersistenceMode(nvmlDevice_t device, nvmlEnableState_t mode)
{
    TRACE("(%p, %u)\n", device, mode);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetComputeMode(nvmlDevice_t device, nvmlComputeMode_t mode)
{
    TRACE("(%p, %u)\n", device, mode);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetEccMode(nvmlDevice_t device, nvmlEnableState_t ecc)
{
    TRACE("(%p, %u)\n", device, ecc);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceClearEccErrorCounts(nvmlDevice_t device, nvmlEccCounterType_t counterType)
{
    TRACE("(%p, %u)\n", device, counterType);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetDriverModel(nvmlDevice_t device, nvmlDriverModel_t driverModel, unsigned int flags)
{
    TRACE("(%p, %u, %u)\n", device, driverModel, flags);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetGpuLockedClocks(nvmlDevice_t device, unsigned int minGpuClockMHz, unsigned int maxGpuClockMHz)
{
    TRACE("(%p, %u, %u)\n", device, minGpuClockMHz, maxGpuClockMHz);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceResetGpuLockedClocks(nvmlDevice_t device)
{
    TRACE("(%p)\n", device);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetMemoryLockedClocks(nvmlDevice_t device, unsigned int minMemClockMHz, unsigned int maxMemClockMHz)
{
    TRACE("(%p, %u, %u)\n", device, minMemClockMHz, maxMemClockMHz);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceResetMemoryLockedClocks(nvmlDevice_t device)
{
    TRACE("(%p)\n", device);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetApplicationsClocks(nvmlDevice_t device, unsigned int memClockMHz, unsigned int graphicsClockMHz)
{
    TRACE("(%p, %u, %u)\n", device, memClockMHz, graphicsClockMHz);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceResetApplicationsClocks(nvmlDevice_t device)
{
    struct nvmlDeviceResetApplicationsClocks_params params = { device, 0 };

    TRACE("(%p)\n", device);

    return NVML_CALL(nvmlDeviceResetApplicationsClocks, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetAutoBoostedClocksEnabled(nvmlDevice_t device, nvmlEnableState_t enabled)
{
    struct nvmlDeviceSetAutoBoostedClocksEnabled_params params = { device, enabled, 0 };

    TRACE("(%p, %u)\n", device, enabled);

    return NVML_CALL(nvmlDeviceSetAutoBoostedClocksEnabled, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetDefaultAutoBoostedClocksEnabled(nvmlDevice_t device, nvmlEnableState_t enabled, unsigned int flags)
{
    TRACE("(%p, %u, %u)\n", device, enabled, flags);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetDefaultFanSpeed_v2(nvmlDevice_t device, unsigned int fan)
{
    struct nvmlDeviceSetDefaultFanSpeed_v2_params params = { device, fan, 0 };

    TRACE("(%p, %u)\n", device, fan);

    return NVML_CALL(nvmlDeviceSetDefaultFanSpeed_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetFanControlPolicy(nvmlDevice_t device, unsigned int fan, nvmlFanControlPolicy_t policy)
{
    struct nvmlDeviceSetFanControlPolicy_params params = { device, fan, policy, 0 };

    TRACE("(%p, %u, %u)\n", device, fan, policy);

    return NVML_CALL(nvmlDeviceSetFanControlPolicy, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetTemperatureThreshold(nvmlDevice_t device, nvmlTemperatureThresholds_t thresholdType, int *temp)
{
    struct nvmlDeviceSetTemperatureThreshold_params params = { device, thresholdType, temp, 0 };

    TRACE("(%p, %u, %p)\n", device, thresholdType, temp);

    return NVML_CALL(nvmlDeviceSetTemperatureThreshold, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetPowerManagementLimit(nvmlDevice_t device, unsigned int limit)
{
    TRACE("(%p, %u)\n", device, limit);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetGpuOperationMode(nvmlDevice_t device, nvmlGpuOperationMode_t mode)
{
    TRACE("(%p, %u)\n", device, mode);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetAPIRestriction(nvmlDevice_t device, nvmlRestrictedAPI_t apiType, nvmlEnableState_t isRestricted)
{
    TRACE("(%p, %u, %u)\n", device, apiType, isRestricted);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceSetFanSpeed_v2(nvmlDevice_t device, unsigned int fan, unsigned int speed)
{
    struct nvmlDeviceSetFanSpeed_v2_params params = { device, fan, speed, 0 };

    TRACE("(%p, %u, %u)\n", device, fan, speed);

    return NVML_CALL(nvmlDeviceSetFanSpeed_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetGpcClkVfOffset(nvmlDevice_t device, int offset)
{
    struct nvmlDeviceSetGpcClkVfOffset_params params = { device, offset, 0 };

    TRACE("(%p, %i)\n", device, offset);

    return NVML_CALL(nvmlDeviceSetGpcClkVfOffset, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetMemClkVfOffset(nvmlDevice_t device, int offset)
{
    struct nvmlDeviceSetMemClkVfOffset_params params = { device, offset, 0 };

    TRACE("(%p, %i)\n", device, offset);

    return NVML_CALL(nvmlDeviceSetMemClkVfOffset, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetAccountingMode(nvmlDevice_t device, nvmlEnableState_t mode)
{
    TRACE("(%p, %u)\n", device, mode);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceClearAccountingPids(nvmlDevice_t device)
{
    TRACE("(%p)\n", device);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkState(nvmlDevice_t device, unsigned int link, nvmlEnableState_t *isActive)
{
    struct nvmlDeviceGetNvLinkState_params params = { device, link, isActive, 0 };

    TRACE("(%p, %u, %p)\n", device, link, isActive);

    return NVML_CALL(nvmlDeviceGetNvLinkState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkVersion(nvmlDevice_t device, unsigned int link, unsigned int *version)
{
    struct nvmlDeviceGetNvLinkVersion_params params = { device, link, version, 0 };

    TRACE("(%p, %u, %p)\n", device, link, version);

    return NVML_CALL(nvmlDeviceGetNvLinkVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkCapability(nvmlDevice_t device, unsigned int link, nvmlNvLinkCapability_t capability, unsigned int *capResult)
{
    struct nvmlDeviceGetNvLinkCapability_params params = { device, link, capability, capResult, 0 };

    TRACE("(%p, %u, %u, %p)\n", device, link, capability, capResult);

    return NVML_CALL(nvmlDeviceGetNvLinkCapability, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkRemotePciInfo_v2(nvmlDevice_t device, unsigned int link, nvmlPciInfo_t *pci)
{
    struct nvmlDeviceGetNvLinkRemotePciInfo_v2_params params = { device, link, pci, 0 };

    TRACE("(%p, %u, %p)\n", device, link, pci);

    return NVML_CALL(nvmlDeviceGetNvLinkRemotePciInfo_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkErrorCounter(nvmlDevice_t device, unsigned int link, nvmlNvLinkErrorCounter_t counter, unsigned long long *counterValue)
{
    struct nvmlDeviceGetNvLinkErrorCounter_params params = { device, link, counter, counterValue, 0 };

    TRACE("(%p, %u, %u, %p)\n", device, link, counter, counterValue);

    return NVML_CALL(nvmlDeviceGetNvLinkErrorCounter, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceResetNvLinkErrorCounters(nvmlDevice_t device, unsigned int link)
{
    struct nvmlDeviceResetNvLinkErrorCounters_params params = { device, link, 0 };

    TRACE("(%p, %u)\n", device, link);

    return NVML_CALL(nvmlDeviceResetNvLinkErrorCounters, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetNvLinkUtilizationControl(nvmlDevice_t device, unsigned int link, unsigned int counter, nvmlNvLinkUtilizationControl_t *control, unsigned int reset)
{
    struct nvmlDeviceSetNvLinkUtilizationControl_params params = { device, link, counter, control, reset, 0 };

    TRACE("(%p, %u, %u, %p, %u)\n", device, link, counter, control, reset);

    return NVML_CALL(nvmlDeviceSetNvLinkUtilizationControl, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkUtilizationControl(nvmlDevice_t device, unsigned int link, unsigned int counter, nvmlNvLinkUtilizationControl_t *control)
{
    struct nvmlDeviceGetNvLinkUtilizationControl_params params = { device, link, counter, control, 0 };

    TRACE("(%p, %u, %u, %p)\n", device, link, counter, control);

    return NVML_CALL(nvmlDeviceGetNvLinkUtilizationControl, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkUtilizationCounter(nvmlDevice_t device, unsigned int link, unsigned int counter, unsigned long long *rxcounter, unsigned long long *txcounter)
{
    struct nvmlDeviceGetNvLinkUtilizationCounter_params params = { device, link, counter, rxcounter, txcounter, 0 };

    TRACE("(%p, %u, %u, %p, %p)\n", device, link, counter, rxcounter, txcounter);

    return NVML_CALL(nvmlDeviceGetNvLinkUtilizationCounter, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceFreezeNvLinkUtilizationCounter(nvmlDevice_t device, unsigned int link, unsigned int counter, nvmlEnableState_t freeze)
{
    struct nvmlDeviceFreezeNvLinkUtilizationCounter_params params = { device, link, counter, freeze, 0 };

    TRACE("(%p, %u, %u, %u)\n", device, link, counter, freeze);

    return NVML_CALL(nvmlDeviceFreezeNvLinkUtilizationCounter, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceResetNvLinkUtilizationCounter(nvmlDevice_t device, unsigned int link, unsigned int counter)
{
    struct nvmlDeviceResetNvLinkUtilizationCounter_params params = { device, link, counter, 0 };

    TRACE("(%p, %u, %u)\n", device, link, counter);

    return NVML_CALL(nvmlDeviceResetNvLinkUtilizationCounter, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkRemoteDeviceType(nvmlDevice_t device, unsigned int link, nvmlIntNvLinkDeviceType_t *pNvLinkDeviceType)
{
    struct nvmlDeviceGetNvLinkRemoteDeviceType_params params = { device, link, pNvLinkDeviceType, 0 };

    TRACE("(%p, %u, %p)\n", device, link, pNvLinkDeviceType);

    return NVML_CALL(nvmlDeviceGetNvLinkRemoteDeviceType, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetNvLinkDeviceLowPowerThreshold(nvmlDevice_t device, nvmlNvLinkPowerThres_t *info)
{
    struct nvmlDeviceSetNvLinkDeviceLowPowerThreshold_params params = { device, info, 0 };

    TRACE("(%p, %p)\n", device, info);

    return NVML_CALL(nvmlDeviceSetNvLinkDeviceLowPowerThreshold, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemSetNvlinkBwMode(unsigned int nvlinkBwMode)
{
    struct nvmlSystemSetNvlinkBwMode_params params = { nvlinkBwMode, 0 };

    TRACE("(%u)\n", nvlinkBwMode);

    return NVML_CALL(nvmlSystemSetNvlinkBwMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemGetNvlinkBwMode(unsigned int *nvlinkBwMode)
{
    struct nvmlSystemGetNvlinkBwMode_params params = { nvlinkBwMode, 0 };

    TRACE("(%p)\n", nvlinkBwMode);

    return NVML_CALL(nvmlSystemGetNvlinkBwMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvlinkSupportedBwModes(nvmlDevice_t device, nvmlNvlinkSupportedBwModes_t *supportedBwMode)
{
    struct nvmlDeviceGetNvlinkSupportedBwModes_params params = { device, supportedBwMode, 0 };

    TRACE("(%p, %p)\n", device, supportedBwMode);

    return NVML_CALL(nvmlDeviceGetNvlinkSupportedBwModes, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvlinkBwMode(nvmlDevice_t device, nvmlNvlinkGetBwMode_t *getBwMode)
{
    struct nvmlDeviceGetNvlinkBwMode_params params = { device, getBwMode, 0 };

    TRACE("(%p, %p)\n", device, getBwMode);

    return NVML_CALL(nvmlDeviceGetNvlinkBwMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetNvlinkBwMode(nvmlDevice_t device, nvmlNvlinkSetBwMode_t *setBwMode)
{
    struct nvmlDeviceSetNvlinkBwMode_params params = { device, setBwMode, 0 };

    TRACE("(%p, %p)\n", device, setBwMode);

    return NVML_CALL(nvmlDeviceSetNvlinkBwMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkInfo(nvmlDevice_t device, nvmlNvLinkInfo_t *info)
{
    struct nvmlDeviceGetNvLinkInfo_params params = { device, info, 0 };

    TRACE("(%p, %p)\n", device, info);

    return NVML_CALL(nvmlDeviceGetNvLinkInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlEventSetCreate(nvmlEventSet_t *set)
{
    struct nvmlEventSetCreate_params params = { set, 0 };

    TRACE("(%p)\n", set);

    return NVML_CALL(nvmlEventSetCreate, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceRegisterEvents(nvmlDevice_t device, unsigned long long eventTypes, nvmlEventSet_t set)
{
    TRACE("(%p, %llu, %p)\n", device, eventTypes, set);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSupportedEventTypes(nvmlDevice_t device, unsigned long long *eventTypes)
{
    nvmlReturn_t result;
    unsigned int index;

    TRACE("(%p, %p)\n", device, eventTypes);

    if (!eventTypes) return NVML_ERROR_INVALID_ARGUMENT;

    /* validate device */
    result = nvmlDeviceGetIndex(device, &index);

    if (result == NVML_SUCCESS) *eventTypes = 0;

    return result;
}

nvmlReturn_t DECLDIR nvmlEventSetWait_v2(nvmlEventSet_t set, nvmlEventData_t * data, unsigned int timeoutms)
{
    struct nvmlEventSetWait_v2_params params = { set, data, timeoutms, 0 };

    TRACE("(%p, %p, %u)\n", set, data, timeoutms);

    return NVML_CALL(nvmlEventSetWait_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlEventSetFree(nvmlEventSet_t set)
{
    struct nvmlEventSetFree_params params = { set, 0 };

    TRACE("(%p)\n", set);

    return NVML_CALL(nvmlEventSetFree, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemEventSetCreate(nvmlSystemEventSetCreateRequest_t *request)
{
    struct nvmlSystemEventSetCreate_params params = { request, 0 };

    TRACE("(%p)\n", request);

    return NVML_CALL(nvmlSystemEventSetCreate, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemEventSetFree(nvmlSystemEventSetFreeRequest_t *request)
{
    struct nvmlSystemEventSetFree_params params = { request, 0 };

    TRACE("(%p)\n", request);

    return NVML_CALL(nvmlSystemEventSetFree, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemRegisterEvents(nvmlSystemRegisterEventRequest_t *request)
{
    struct nvmlSystemRegisterEvents_params params = { request, 0 };

    TRACE("(%p)\n", request);

    return NVML_CALL(nvmlSystemRegisterEvents, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSystemEventSetWait(nvmlSystemEventSetWaitRequest_t *request)
{
    struct nvmlSystemEventSetWait_params params = { request, 0 };

    TRACE("(%p)\n", request);

    return NVML_CALL(nvmlSystemEventSetWait, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceModifyDrainState(nvmlPciInfo_t *pciInfo, nvmlEnableState_t newState)
{
    TRACE("(%p, %u)\n", pciInfo, newState);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceQueryDrainState(nvmlPciInfo_t *pciInfo, nvmlEnableState_t *currentState)
{
    TRACE("(%p, %p)\n", pciInfo, currentState);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceRemoveGpu_v2(nvmlPciInfo_t *pciInfo, nvmlDetachGpuState_t gpuState, nvmlPcieLinkState_t linkState)
{
    TRACE("(%p, %u, %u)\n", pciInfo, gpuState, linkState);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceDiscoverGpus(nvmlPciInfo_t *pciInfo)
{
    TRACE("(%p)\n", pciInfo);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetFieldValues(nvmlDevice_t device, int valuesCount, nvmlFieldValue_t *values)
{
    struct nvmlDeviceGetFieldValues_params params = { device, valuesCount, values, 0 };

    TRACE("(%p, %i, %p)\n", device, valuesCount, values);

    return NVML_CALL(nvmlDeviceGetFieldValues, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceClearFieldValues(nvmlDevice_t device, int valuesCount, nvmlFieldValue_t *values)
{
    struct nvmlDeviceClearFieldValues_params params = { device, valuesCount, values, 0 };

    TRACE("(%p, %i, %p)\n", device, valuesCount, values);

    return NVML_CALL(nvmlDeviceClearFieldValues, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVirtualizationMode(nvmlDevice_t device, nvmlGpuVirtualizationMode_t *pVirtualMode)
{
    struct nvmlDeviceGetVirtualizationMode_params params = { device, pVirtualMode, 0 };

    TRACE("(%p, %p)\n", device, pVirtualMode);

    return NVML_CALL(nvmlDeviceGetVirtualizationMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHostVgpuMode(nvmlDevice_t device, nvmlHostVgpuMode_t *pHostVgpuMode)
{
    struct nvmlDeviceGetHostVgpuMode_params params = { device, pHostVgpuMode, 0 };

    TRACE("(%p, %p)\n", device, pHostVgpuMode);

    return NVML_CALL(nvmlDeviceGetHostVgpuMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetVirtualizationMode(nvmlDevice_t device, nvmlGpuVirtualizationMode_t virtualMode)
{
    struct nvmlDeviceSetVirtualizationMode_params params = { device, virtualMode, 0 };

    TRACE("(%p, %u)\n", device, virtualMode);

    return NVML_CALL(nvmlDeviceSetVirtualizationMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuHeterogeneousMode(nvmlDevice_t device, nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode)
{
    struct nvmlDeviceGetVgpuHeterogeneousMode_params params = { device, pHeterogeneousMode, 0 };

    TRACE("(%p, %p)\n", device, pHeterogeneousMode);

    return NVML_CALL(nvmlDeviceGetVgpuHeterogeneousMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetVgpuHeterogeneousMode(nvmlDevice_t device, const nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode)
{
    struct nvmlDeviceSetVgpuHeterogeneousMode_params params = { device, pHeterogeneousMode, 0 };

    TRACE("(%p, %p)\n", device, pHeterogeneousMode);

    return NVML_CALL(nvmlDeviceSetVgpuHeterogeneousMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetPlacementId(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuPlacementId_t *pPlacement)
{
    struct nvmlVgpuInstanceGetPlacementId_params params = { vgpuInstance, pPlacement, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, pPlacement);

    return NVML_CALL(nvmlVgpuInstanceGetPlacementId, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuTypeSupportedPlacements(nvmlDevice_t device, nvmlVgpuTypeId_t vgpuTypeId, nvmlVgpuPlacementList_t *pPlacementList)
{
    struct nvmlDeviceGetVgpuTypeSupportedPlacements_params params = { device, vgpuTypeId, pPlacementList, 0 };

    TRACE("(%p, %u, %p)\n", device, vgpuTypeId, pPlacementList);

    return NVML_CALL(nvmlDeviceGetVgpuTypeSupportedPlacements, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuTypeCreatablePlacements(nvmlDevice_t device, nvmlVgpuTypeId_t vgpuTypeId, nvmlVgpuPlacementList_t *pPlacementList)
{
    struct nvmlDeviceGetVgpuTypeCreatablePlacements_params params = { device, vgpuTypeId, pPlacementList, 0 };

    TRACE("(%p, %u, %p)\n", device, vgpuTypeId, pPlacementList);

    return NVML_CALL(nvmlDeviceGetVgpuTypeCreatablePlacements, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetGspHeapSize(nvmlVgpuTypeId_t vgpuTypeId, unsigned long long *gspHeapSize)
{
    struct nvmlVgpuTypeGetGspHeapSize_params params = { vgpuTypeId, gspHeapSize, 0 };

    TRACE("(%u, %p)\n", vgpuTypeId, gspHeapSize);

    return NVML_CALL(nvmlVgpuTypeGetGspHeapSize, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetFbReservation(nvmlVgpuTypeId_t vgpuTypeId, unsigned long long *fbReservation)
{
    struct nvmlVgpuTypeGetFbReservation_params params = { vgpuTypeId, fbReservation, 0 };

    TRACE("(%u, %p)\n", vgpuTypeId, fbReservation);

    return NVML_CALL(nvmlVgpuTypeGetFbReservation, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetRuntimeStateSize(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuRuntimeState_t *pState)
{
    struct nvmlVgpuInstanceGetRuntimeStateSize_params params = { vgpuInstance, pState, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, pState);

    return NVML_CALL(nvmlVgpuInstanceGetRuntimeStateSize, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetVgpuCapabilities(nvmlDevice_t device, nvmlDeviceVgpuCapability_t capability, nvmlEnableState_t state)
{
    struct nvmlDeviceSetVgpuCapabilities_params params = { device, capability, state, 0 };

    TRACE("(%p, %u, %u)\n", device, capability, state);

    return NVML_CALL(nvmlDeviceSetVgpuCapabilities, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGridLicensableFeatures_v4(nvmlDevice_t device, nvmlGridLicensableFeatures_t *pGridLicensableFeatures)
{
    struct nvmlDeviceGetGridLicensableFeatures_v4_params params = { device, pGridLicensableFeatures, 0 };

    TRACE("(%p, %p)\n", device, pGridLicensableFeatures);

    return NVML_CALL(nvmlDeviceGetGridLicensableFeatures_v4, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGetVgpuDriverCapabilities(nvmlVgpuDriverCapability_t capability, unsigned int *capResult)
{
    struct nvmlGetVgpuDriverCapabilities_params params = { capability, capResult, 0 };

    TRACE("(%u, %p)\n", capability, capResult);

    return NVML_CALL(nvmlGetVgpuDriverCapabilities, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuCapabilities(nvmlDevice_t device, nvmlDeviceVgpuCapability_t capability, unsigned int *capResult)
{
    struct nvmlDeviceGetVgpuCapabilities_params params = { device, capability, capResult, 0 };

    TRACE("(%p, %u, %p)\n", device, capability, capResult);

    return NVML_CALL(nvmlDeviceGetVgpuCapabilities, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSupportedVgpus(nvmlDevice_t device, unsigned int *vgpuCount, nvmlVgpuTypeId_t *vgpuTypeIds)
{
    struct nvmlDeviceGetSupportedVgpus_params params = { device, vgpuCount, vgpuTypeIds, 0 };

    TRACE("(%p, %p, %p)\n", device, vgpuCount, vgpuTypeIds);

    return NVML_CALL(nvmlDeviceGetSupportedVgpus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCreatableVgpus(nvmlDevice_t device, unsigned int *vgpuCount, nvmlVgpuTypeId_t *vgpuTypeIds)
{
    struct nvmlDeviceGetCreatableVgpus_params params = { device, vgpuCount, vgpuTypeIds, 0 };

    TRACE("(%p, %p, %p)\n", device, vgpuCount, vgpuTypeIds);

    return NVML_CALL(nvmlDeviceGetCreatableVgpus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetClass(nvmlVgpuTypeId_t vgpuTypeId, char *vgpuTypeClass, unsigned int *size)
{
    struct nvmlVgpuTypeGetClass_params params = { vgpuTypeId, vgpuTypeClass, size, 0 };

    TRACE("(%u, %p, %p)\n", vgpuTypeId, vgpuTypeClass, size);

    return NVML_CALL(nvmlVgpuTypeGetClass, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetName(nvmlVgpuTypeId_t vgpuTypeId, char *vgpuTypeName, unsigned int *size)
{
    struct nvmlVgpuTypeGetName_params params = { vgpuTypeId, vgpuTypeName, size, 0 };

    TRACE("(%u, %p, %p)\n", vgpuTypeId, vgpuTypeName, size);

    return NVML_CALL(nvmlVgpuTypeGetName, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetGpuInstanceProfileId(nvmlVgpuTypeId_t vgpuTypeId, unsigned int *gpuInstanceProfileId)
{
    struct nvmlVgpuTypeGetGpuInstanceProfileId_params params = { vgpuTypeId, gpuInstanceProfileId, 0 };

    TRACE("(%u, %p)\n", vgpuTypeId, gpuInstanceProfileId);

    return NVML_CALL(nvmlVgpuTypeGetGpuInstanceProfileId, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetDeviceID(nvmlVgpuTypeId_t vgpuTypeId, unsigned long long *deviceID, unsigned long long *subsystemID)
{
    struct nvmlVgpuTypeGetDeviceID_params params = { vgpuTypeId, deviceID, subsystemID, 0 };

    TRACE("(%u, %p, %p)\n", vgpuTypeId, deviceID, subsystemID);

    return NVML_CALL(nvmlVgpuTypeGetDeviceID, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetFramebufferSize(nvmlVgpuTypeId_t vgpuTypeId, unsigned long long *fbSize)
{
    struct nvmlVgpuTypeGetFramebufferSize_params params = { vgpuTypeId, fbSize, 0 };

    TRACE("(%u, %p)\n", vgpuTypeId, fbSize);

    return NVML_CALL(nvmlVgpuTypeGetFramebufferSize, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetNumDisplayHeads(nvmlVgpuTypeId_t vgpuTypeId, unsigned int *numDisplayHeads)
{
    struct nvmlVgpuTypeGetNumDisplayHeads_params params = { vgpuTypeId, numDisplayHeads, 0 };

    TRACE("(%u, %p)\n", vgpuTypeId, numDisplayHeads);

    return NVML_CALL(nvmlVgpuTypeGetNumDisplayHeads, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetResolution(nvmlVgpuTypeId_t vgpuTypeId, unsigned int displayIndex, unsigned int *xdim, unsigned int *ydim)
{
    struct nvmlVgpuTypeGetResolution_params params = { vgpuTypeId, displayIndex, xdim, ydim, 0 };

    TRACE("(%u, %u, %p, %p)\n", vgpuTypeId, displayIndex, xdim, ydim);

    return NVML_CALL(nvmlVgpuTypeGetResolution, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetLicense(nvmlVgpuTypeId_t vgpuTypeId, char *vgpuTypeLicenseString, unsigned int size)
{
    struct nvmlVgpuTypeGetLicense_params params = { vgpuTypeId, vgpuTypeLicenseString, size, 0 };

    TRACE("(%u, %p, %u)\n", vgpuTypeId, vgpuTypeLicenseString, size);

    return NVML_CALL(nvmlVgpuTypeGetLicense, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetFrameRateLimit(nvmlVgpuTypeId_t vgpuTypeId, unsigned int *frameRateLimit)
{
    struct nvmlVgpuTypeGetFrameRateLimit_params params = { vgpuTypeId, frameRateLimit, 0 };

    TRACE("(%u, %p)\n", vgpuTypeId, frameRateLimit);

    return NVML_CALL(nvmlVgpuTypeGetFrameRateLimit, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetMaxInstances(nvmlDevice_t device, nvmlVgpuTypeId_t vgpuTypeId, unsigned int *vgpuInstanceCount)
{
    struct nvmlVgpuTypeGetMaxInstances_params params = { device, vgpuTypeId, vgpuInstanceCount, 0 };

    TRACE("(%p, %u, %p)\n", device, vgpuTypeId, vgpuInstanceCount);

    return NVML_CALL(nvmlVgpuTypeGetMaxInstances, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetMaxInstancesPerVm(nvmlVgpuTypeId_t vgpuTypeId, unsigned int *vgpuInstanceCountPerVm)
{
    struct nvmlVgpuTypeGetMaxInstancesPerVm_params params = { vgpuTypeId, vgpuInstanceCountPerVm, 0 };

    TRACE("(%u, %p)\n", vgpuTypeId, vgpuInstanceCountPerVm);

    return NVML_CALL(nvmlVgpuTypeGetMaxInstancesPerVm, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetBAR1Info(nvmlVgpuTypeId_t vgpuTypeId, nvmlVgpuTypeBar1Info_t *bar1Info)
{
    struct nvmlVgpuTypeGetBAR1Info_params params = { vgpuTypeId, bar1Info, 0 };

    TRACE("(%u, %p)\n", vgpuTypeId, bar1Info);

    return NVML_CALL(nvmlVgpuTypeGetBAR1Info, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetActiveVgpus(nvmlDevice_t device, unsigned int *vgpuCount, nvmlVgpuInstance_t *vgpuInstances)
{
    struct nvmlDeviceGetActiveVgpus_params params = { device, vgpuCount, vgpuInstances, 0 };

    TRACE("(%p, %p, %p)\n", device, vgpuCount, vgpuInstances);

    return NVML_CALL(nvmlDeviceGetActiveVgpus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetVmID(nvmlVgpuInstance_t vgpuInstance, char *vmId, unsigned int size, nvmlVgpuVmIdType_t *vmIdType)
{
    struct nvmlVgpuInstanceGetVmID_params params = { vgpuInstance, vmId, size, vmIdType, 0 };

    TRACE("(%u, %p, %u, %p)\n", vgpuInstance, vmId, size, vmIdType);

    return NVML_CALL(nvmlVgpuInstanceGetVmID, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetUUID(nvmlVgpuInstance_t vgpuInstance, char *uuid, unsigned int size)
{
    struct nvmlVgpuInstanceGetUUID_params params = { vgpuInstance, uuid, size, 0 };

    TRACE("(%u, %p, %u)\n", vgpuInstance, uuid, size);

    return NVML_CALL(nvmlVgpuInstanceGetUUID, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetVmDriverVersion(nvmlVgpuInstance_t vgpuInstance, char* version, unsigned int length)
{
    struct nvmlVgpuInstanceGetVmDriverVersion_params params = { vgpuInstance, version, length, 0 };

    TRACE("(%u, %p, %u)\n", vgpuInstance, version, length);

    return NVML_CALL(nvmlVgpuInstanceGetVmDriverVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetFbUsage(nvmlVgpuInstance_t vgpuInstance, unsigned long long *fbUsage)
{
    struct nvmlVgpuInstanceGetFbUsage_params params = { vgpuInstance, fbUsage, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, fbUsage);

    return NVML_CALL(nvmlVgpuInstanceGetFbUsage, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetLicenseStatus(nvmlVgpuInstance_t vgpuInstance, unsigned int *licensed)
{
    struct nvmlVgpuInstanceGetLicenseStatus_params params = { vgpuInstance, licensed, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, licensed);

    return NVML_CALL(nvmlVgpuInstanceGetLicenseStatus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetType(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuTypeId_t *vgpuTypeId)
{
    struct nvmlVgpuInstanceGetType_params params = { vgpuInstance, vgpuTypeId, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, vgpuTypeId);

    return NVML_CALL(nvmlVgpuInstanceGetType, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetFrameRateLimit(nvmlVgpuInstance_t vgpuInstance, unsigned int *frameRateLimit)
{
    struct nvmlVgpuInstanceGetFrameRateLimit_params params = { vgpuInstance, frameRateLimit, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, frameRateLimit);

    return NVML_CALL(nvmlVgpuInstanceGetFrameRateLimit, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetEccMode(nvmlVgpuInstance_t vgpuInstance, nvmlEnableState_t *eccMode)
{
    struct nvmlVgpuInstanceGetEccMode_params params = { vgpuInstance, eccMode, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, eccMode);

    return NVML_CALL(nvmlVgpuInstanceGetEccMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetEncoderCapacity(nvmlVgpuInstance_t vgpuInstance, unsigned int *encoderCapacity)
{
    struct nvmlVgpuInstanceGetEncoderCapacity_params params = { vgpuInstance, encoderCapacity, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, encoderCapacity);

    return NVML_CALL(nvmlVgpuInstanceGetEncoderCapacity, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceSetEncoderCapacity(nvmlVgpuInstance_t vgpuInstance, unsigned int encoderCapacity)
{
    struct nvmlVgpuInstanceSetEncoderCapacity_params params = { vgpuInstance, encoderCapacity, 0 };

    TRACE("(%u, %u)\n", vgpuInstance, encoderCapacity);

    return NVML_CALL(nvmlVgpuInstanceSetEncoderCapacity, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetEncoderStats(nvmlVgpuInstance_t vgpuInstance, unsigned int *sessionCount, unsigned int *averageFps, unsigned int *averageLatency)
{
    struct nvmlVgpuInstanceGetEncoderStats_params params = { vgpuInstance, sessionCount, averageFps, averageLatency, 0 };

    TRACE("(%u, %p, %p, %p)\n", vgpuInstance, sessionCount, averageFps, averageLatency);

    return NVML_CALL(nvmlVgpuInstanceGetEncoderStats, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetEncoderSessions(nvmlVgpuInstance_t vgpuInstance, unsigned int *sessionCount, nvmlEncoderSessionInfo_t *sessionInfo)
{
    struct nvmlVgpuInstanceGetEncoderSessions_params params = { vgpuInstance, sessionCount, sessionInfo, 0 };

    TRACE("(%u, %p, %p)\n", vgpuInstance, sessionCount, sessionInfo);

    return NVML_CALL(nvmlVgpuInstanceGetEncoderSessions, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetFBCStats(nvmlVgpuInstance_t vgpuInstance, nvmlFBCStats_t *fbcStats)
{
    struct nvmlVgpuInstanceGetFBCStats_params params = { vgpuInstance, fbcStats, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, fbcStats);

    return NVML_CALL(nvmlVgpuInstanceGetFBCStats, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetFBCSessions(nvmlVgpuInstance_t vgpuInstance, unsigned int *sessionCount, nvmlFBCSessionInfo_t *sessionInfo)
{
    struct nvmlVgpuInstanceGetFBCSessions_params params = { vgpuInstance, sessionCount, sessionInfo, 0 };

    TRACE("(%u, %p, %p)\n", vgpuInstance, sessionCount, sessionInfo);

    return NVML_CALL(nvmlVgpuInstanceGetFBCSessions, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetGpuInstanceId(nvmlVgpuInstance_t vgpuInstance, unsigned int *gpuInstanceId)
{
    struct nvmlVgpuInstanceGetGpuInstanceId_params params = { vgpuInstance, gpuInstanceId, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, gpuInstanceId);

    return NVML_CALL(nvmlVgpuInstanceGetGpuInstanceId, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetGpuPciId(nvmlVgpuInstance_t vgpuInstance, char *vgpuPciId, unsigned int *length)
{
    struct nvmlVgpuInstanceGetGpuPciId_params params = { vgpuInstance, vgpuPciId, length, 0 };

    TRACE("(%u, %p, %p)\n", vgpuInstance, vgpuPciId, length);

    return NVML_CALL(nvmlVgpuInstanceGetGpuPciId, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetCapabilities(nvmlVgpuTypeId_t vgpuTypeId, nvmlVgpuCapability_t capability, unsigned int *capResult)
{
    struct nvmlVgpuTypeGetCapabilities_params params = { vgpuTypeId, capability, capResult, 0 };

    TRACE("(%u, %u, %p)\n", vgpuTypeId, capability, capResult);

    return NVML_CALL(nvmlVgpuTypeGetCapabilities, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetMdevUUID(nvmlVgpuInstance_t vgpuInstance, char *mdevUuid, unsigned int size)
{
    struct nvmlVgpuInstanceGetMdevUUID_params params = { vgpuInstance, mdevUuid, size, 0 };

    TRACE("(%u, %p, %u)\n", vgpuInstance, mdevUuid, size);

    return NVML_CALL(nvmlVgpuInstanceGetMdevUUID, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetCreatableVgpus(nvmlGpuInstance_t gpuInstance, nvmlVgpuTypeIdInfo_t *pVgpus)
{
    struct nvmlGpuInstanceGetCreatableVgpus_params params = { gpuInstance, pVgpus, 0 };

    TRACE("(%p, %p)\n", gpuInstance, pVgpus);

    return NVML_CALL(nvmlGpuInstanceGetCreatableVgpus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuTypeGetMaxInstancesPerGpuInstance(nvmlVgpuTypeMaxInstance_t *pMaxInstance)
{
    struct nvmlVgpuTypeGetMaxInstancesPerGpuInstance_params params = { pMaxInstance, 0 };

    TRACE("(%p)\n", pMaxInstance);

    return NVML_CALL(nvmlVgpuTypeGetMaxInstancesPerGpuInstance, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetActiveVgpus(nvmlGpuInstance_t gpuInstance, nvmlActiveVgpuInstanceInfo_t *pVgpuInstanceInfo)
{
    struct nvmlGpuInstanceGetActiveVgpus_params params = { gpuInstance, pVgpuInstanceInfo, 0 };

    TRACE("(%p, %p)\n", gpuInstance, pVgpuInstanceInfo);

    return NVML_CALL(nvmlGpuInstanceGetActiveVgpus, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceSetVgpuSchedulerState(nvmlGpuInstance_t gpuInstance, nvmlVgpuSchedulerState_t *pScheduler)
{
    struct nvmlGpuInstanceSetVgpuSchedulerState_params params = { gpuInstance, pScheduler, 0 };

    TRACE("(%p, %p)\n", gpuInstance, pScheduler);

    return NVML_CALL(nvmlGpuInstanceSetVgpuSchedulerState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetVgpuSchedulerState(nvmlGpuInstance_t gpuInstance, nvmlVgpuSchedulerStateInfo_t *pSchedulerStateInfo)
{
    struct nvmlGpuInstanceGetVgpuSchedulerState_params params = { gpuInstance, pSchedulerStateInfo, 0 };

    TRACE("(%p, %p)\n", gpuInstance, pSchedulerStateInfo);

    return NVML_CALL(nvmlGpuInstanceGetVgpuSchedulerState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetVgpuSchedulerLog(nvmlGpuInstance_t gpuInstance, nvmlVgpuSchedulerLogInfo_t *pSchedulerLogInfo)
{
    struct nvmlGpuInstanceGetVgpuSchedulerLog_params params = { gpuInstance, pSchedulerLogInfo, 0 };

    TRACE("(%p, %p)\n", gpuInstance, pSchedulerLogInfo);

    return NVML_CALL(nvmlGpuInstanceGetVgpuSchedulerLog, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetVgpuTypeCreatablePlacements(nvmlGpuInstance_t gpuInstance, nvmlVgpuCreatablePlacementInfo_t *pCreatablePlacementInfo)
{
    struct nvmlGpuInstanceGetVgpuTypeCreatablePlacements_params params = { gpuInstance, pCreatablePlacementInfo, 0 };

    TRACE("(%p, %p)\n", gpuInstance, pCreatablePlacementInfo);

    return NVML_CALL(nvmlGpuInstanceGetVgpuTypeCreatablePlacements, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetVgpuHeterogeneousMode(nvmlGpuInstance_t gpuInstance, nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode)
{
    struct nvmlGpuInstanceGetVgpuHeterogeneousMode_params params = { gpuInstance, pHeterogeneousMode, 0 };

    TRACE("(%p, %p)\n", gpuInstance, pHeterogeneousMode);

    return NVML_CALL(nvmlGpuInstanceGetVgpuHeterogeneousMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceSetVgpuHeterogeneousMode(nvmlGpuInstance_t gpuInstance, const nvmlVgpuHeterogeneousMode_t *pHeterogeneousMode)
{
    struct nvmlGpuInstanceSetVgpuHeterogeneousMode_params params = { gpuInstance, pHeterogeneousMode, 0 };

    TRACE("(%p, %p)\n", gpuInstance, pHeterogeneousMode);

    return NVML_CALL(nvmlGpuInstanceSetVgpuHeterogeneousMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetMetadata(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuMetadata_t *vgpuMetadata, unsigned int *bufferSize)
{
    struct nvmlVgpuInstanceGetMetadata_params params = { vgpuInstance, vgpuMetadata, bufferSize, 0 };

    TRACE("(%u, %p, %p)\n", vgpuInstance, vgpuMetadata, bufferSize);

    return NVML_CALL(nvmlVgpuInstanceGetMetadata, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuMetadata(nvmlDevice_t device, nvmlVgpuPgpuMetadata_t *pgpuMetadata, unsigned int *bufferSize)
{
    struct nvmlDeviceGetVgpuMetadata_params params = { device, pgpuMetadata, bufferSize, 0 };

    TRACE("(%p, %p, %p)\n", device, pgpuMetadata, bufferSize);

    return NVML_CALL(nvmlDeviceGetVgpuMetadata, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGetVgpuCompatibility(nvmlVgpuMetadata_t *vgpuMetadata, nvmlVgpuPgpuMetadata_t *pgpuMetadata, nvmlVgpuPgpuCompatibility_t *compatibilityInfo)
{
    struct nvmlGetVgpuCompatibility_params params = { vgpuMetadata, pgpuMetadata, compatibilityInfo, 0 };

    TRACE("(%p, %p, %p)\n", vgpuMetadata, pgpuMetadata, compatibilityInfo);

    return NVML_CALL(nvmlGetVgpuCompatibility, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPgpuMetadataString(nvmlDevice_t device, char *pgpuMetadata, unsigned int *bufferSize)
{
    struct nvmlDeviceGetPgpuMetadataString_params params = { device, pgpuMetadata, bufferSize, 0 };

    TRACE("(%p, %p, %p)\n", device, pgpuMetadata, bufferSize);

    return NVML_CALL(nvmlDeviceGetPgpuMetadataString, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuSchedulerLog(nvmlDevice_t device, nvmlVgpuSchedulerLog_t *pSchedulerLog)
{
    struct nvmlDeviceGetVgpuSchedulerLog_params params = { device, pSchedulerLog, 0 };

    TRACE("(%p, %p)\n", device, pSchedulerLog);

    return NVML_CALL(nvmlDeviceGetVgpuSchedulerLog, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuSchedulerState(nvmlDevice_t device, nvmlVgpuSchedulerGetState_t *pSchedulerState)
{
    struct nvmlDeviceGetVgpuSchedulerState_params params = { device, pSchedulerState, 0 };

    TRACE("(%p, %p)\n", device, pSchedulerState);

    return NVML_CALL(nvmlDeviceGetVgpuSchedulerState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuSchedulerCapabilities(nvmlDevice_t device, nvmlVgpuSchedulerCapabilities_t *pCapabilities)
{
    struct nvmlDeviceGetVgpuSchedulerCapabilities_params params = { device, pCapabilities, 0 };

    TRACE("(%p, %p)\n", device, pCapabilities);

    return NVML_CALL(nvmlDeviceGetVgpuSchedulerCapabilities, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetVgpuSchedulerState(nvmlDevice_t device, nvmlVgpuSchedulerSetState_t *pSchedulerState)
{
    struct nvmlDeviceSetVgpuSchedulerState_params params = { device, pSchedulerState, 0 };

    TRACE("(%p, %p)\n", device, pSchedulerState);

    return NVML_CALL(nvmlDeviceSetVgpuSchedulerState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGetVgpuVersion(nvmlVgpuVersion_t *supported, nvmlVgpuVersion_t *current)
{
    struct nvmlGetVgpuVersion_params params = { supported, current, 0 };

    TRACE("(%p, %p)\n", supported, current);

    return NVML_CALL(nvmlGetVgpuVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlSetVgpuVersion(nvmlVgpuVersion_t *vgpuVersion)
{
    struct nvmlSetVgpuVersion_params params = { vgpuVersion, 0 };

    TRACE("(%p)\n", vgpuVersion);

    return NVML_CALL(nvmlSetVgpuVersion, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuUtilization(nvmlDevice_t device, unsigned long long lastSeenTimeStamp, nvmlValueType_t *sampleValType, unsigned int *vgpuInstanceSamplesCount, nvmlVgpuInstanceUtilizationSample_t *utilizationSamples)
{
    struct nvmlDeviceGetVgpuUtilization_params params = { device, lastSeenTimeStamp, sampleValType, vgpuInstanceSamplesCount, utilizationSamples, 0 };

    TRACE("(%p, %llu, %p, %p, %p)\n", device, lastSeenTimeStamp, sampleValType, vgpuInstanceSamplesCount, utilizationSamples);

    return NVML_CALL(nvmlDeviceGetVgpuUtilization, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuInstancesUtilizationInfo(nvmlDevice_t device, nvmlVgpuInstancesUtilizationInfo_t *vgpuUtilInfo)
{
    struct nvmlDeviceGetVgpuInstancesUtilizationInfo_params params = { device, vgpuUtilInfo, 0 };

    TRACE("(%p, %p)\n", device, vgpuUtilInfo);

    return NVML_CALL(nvmlDeviceGetVgpuInstancesUtilizationInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuProcessUtilization(nvmlDevice_t device, unsigned long long lastSeenTimeStamp, unsigned int *vgpuProcessSamplesCount, nvmlVgpuProcessUtilizationSample_t *utilizationSamples)
{
    struct nvmlDeviceGetVgpuProcessUtilization_params params = { device, lastSeenTimeStamp, vgpuProcessSamplesCount, utilizationSamples, 0 };

    TRACE("(%p, %llu, %p, %p)\n", device, lastSeenTimeStamp, vgpuProcessSamplesCount, utilizationSamples);

    return NVML_CALL(nvmlDeviceGetVgpuProcessUtilization, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetVgpuProcessesUtilizationInfo(nvmlDevice_t device, nvmlVgpuProcessesUtilizationInfo_t *vgpuProcUtilInfo)
{
    struct nvmlDeviceGetVgpuProcessesUtilizationInfo_params params = { device, vgpuProcUtilInfo, 0 };

    TRACE("(%p, %p)\n", device, vgpuProcUtilInfo);

    return NVML_CALL(nvmlDeviceGetVgpuProcessesUtilizationInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetAccountingMode(nvmlVgpuInstance_t vgpuInstance, nvmlEnableState_t *mode)
{
    struct nvmlVgpuInstanceGetAccountingMode_params params = { vgpuInstance, mode, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, mode);

    return NVML_CALL(nvmlVgpuInstanceGetAccountingMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetAccountingPids(nvmlVgpuInstance_t vgpuInstance, unsigned int *count, unsigned int *pids)
{
    struct nvmlVgpuInstanceGetAccountingPids_params params = { vgpuInstance, count, pids, 0 };

    TRACE("(%u, %p, %p)\n", vgpuInstance, count, pids);

    return NVML_CALL(nvmlVgpuInstanceGetAccountingPids, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetAccountingStats(nvmlVgpuInstance_t vgpuInstance, unsigned int pid, nvmlAccountingStats_t *stats)
{
    struct nvmlVgpuInstanceGetAccountingStats_params params = { vgpuInstance, pid, stats, 0 };

    TRACE("(%u, %u, %p)\n", vgpuInstance, pid, stats);

    return NVML_CALL(nvmlVgpuInstanceGetAccountingStats, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceClearAccountingPids(nvmlVgpuInstance_t vgpuInstance)
{
    struct nvmlVgpuInstanceClearAccountingPids_params params = { vgpuInstance, 0 };

    TRACE("(%u)\n", vgpuInstance);

    return NVML_CALL(nvmlVgpuInstanceClearAccountingPids, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetLicenseInfo_v2(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuLicenseInfo_t *licenseInfo)
{
    struct nvmlVgpuInstanceGetLicenseInfo_v2_params params = { vgpuInstance, licenseInfo, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, licenseInfo);

    return NVML_CALL(nvmlVgpuInstanceGetLicenseInfo_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGetExcludedDeviceCount(unsigned int *deviceCount)
{
    struct nvmlGetExcludedDeviceCount_params params = { deviceCount, 0 };

    TRACE("(%p)\n", deviceCount);

    return NVML_CALL(nvmlGetExcludedDeviceCount, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGetExcludedDeviceInfoByIndex(unsigned int index, nvmlExcludedDeviceInfo_t *info)
{
    struct nvmlGetExcludedDeviceInfoByIndex_params params = { index, info, 0 };

    TRACE("(%u, %p)\n", index, info);

    return NVML_CALL(nvmlGetExcludedDeviceInfoByIndex, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceReadWritePRM_v1(nvmlDevice_t device, nvmlPRMTLV_v1_t *buffer)
{
    TRACE("(%p, %p)\n", device, buffer);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceReadPRMCounters_v1(nvmlDevice_t device, nvmlPRMCounterList_v1_t *counterList)
{
    TRACE("(%p, %p)\n", device, counterList);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceSetMigMode(nvmlDevice_t device, unsigned int mode, nvmlReturn_t *activationStatus)
{
    TRACE("(%p, %u, %p)\n", device, mode, activationStatus);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMigMode(nvmlDevice_t device, unsigned int *currentMode, unsigned int *pendingMode)
{
    struct nvmlDeviceGetMigMode_params params = { device, currentMode, pendingMode, 0 };

    TRACE("(%p, %p, %p)\n", device, currentMode, pendingMode);

    return NVML_CALL(nvmlDeviceGetMigMode, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstanceProfileInfo(nvmlDevice_t device, unsigned int profile, nvmlGpuInstanceProfileInfo_t *info)
{
    TRACE("(%p, %u, %p)\n", device, profile, info);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstanceProfileInfoV(nvmlDevice_t device, unsigned int profile, nvmlGpuInstanceProfileInfo_v2_t *info)
{
    TRACE("(%p, %u, %p)\n", device, profile, info);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstanceProfileInfoByIdV(nvmlDevice_t device, unsigned int profileId, nvmlGpuInstanceProfileInfo_v2_t *info)
{
    TRACE("(%p, %u, %p)\n", device, profileId, info);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstancePossiblePlacements_v2(nvmlDevice_t device, unsigned int profileId, nvmlGpuInstancePlacement_t *placements, unsigned int *count)
{
    TRACE("(%p, %u, %p, %p)\n", device, profileId, placements, count);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstanceRemainingCapacity(nvmlDevice_t device, unsigned int profileId, unsigned int *count)
{
    TRACE("(%p, %u, %p)\n", device, profileId, count);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceCreateGpuInstance(nvmlDevice_t device, unsigned int profileId, nvmlGpuInstance_t *gpuInstance)
{
    TRACE("(%p, %u, %p)\n", device, profileId, gpuInstance);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceCreateGpuInstanceWithPlacement(nvmlDevice_t device, unsigned int profileId, const nvmlGpuInstancePlacement_t *placement, nvmlGpuInstance_t *gpuInstance)
{
    TRACE("(%p, %u, %p, %p)\n", device, profileId, placement, gpuInstance);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceDestroy(nvmlGpuInstance_t gpuInstance)
{
    TRACE("(%p)\n", gpuInstance);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstances(nvmlDevice_t device, unsigned int profileId, nvmlGpuInstance_t *gpuInstances, unsigned int *count)
{
    TRACE("(%p, %u, %p, %p)\n", device, profileId, gpuInstances, count);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstanceById(nvmlDevice_t device, unsigned int id, nvmlGpuInstance_t *gpuInstance)
{
    TRACE("(%p, %u, %p)\n", device, id, gpuInstance);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetInfo(nvmlGpuInstance_t gpuInstance, nvmlGpuInstanceInfo_t *info)
{
    TRACE("(%p, %p)\n", gpuInstance, info);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetComputeInstanceProfileInfo(nvmlGpuInstance_t gpuInstance, unsigned int profile, unsigned int engProfile, nvmlComputeInstanceProfileInfo_t *info)
{
    TRACE("(%p, %u, %u, %p)\n", gpuInstance, profile, engProfile, info);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetComputeInstanceProfileInfoV(nvmlGpuInstance_t gpuInstance, unsigned int profile, unsigned int engProfile, nvmlComputeInstanceProfileInfo_v2_t *info)
{
    TRACE("(%p, %u, %u, %p)\n", gpuInstance, profile, engProfile, info);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetComputeInstanceRemainingCapacity(nvmlGpuInstance_t gpuInstance, unsigned int profileId, unsigned int *count)
{
    TRACE("(%p, %u, %p)\n", gpuInstance, profileId, count);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetComputeInstancePossiblePlacements(nvmlGpuInstance_t gpuInstance, unsigned int profileId, nvmlComputeInstancePlacement_t *placements, unsigned int *count)
{
    TRACE("(%p, %u, %p, %p)\n", gpuInstance, profileId, placements, count);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceCreateComputeInstance(nvmlGpuInstance_t gpuInstance, unsigned int profileId, nvmlComputeInstance_t *computeInstance)
{
    TRACE("(%p, %u, %p)\n", gpuInstance, profileId, computeInstance);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceCreateComputeInstanceWithPlacement(nvmlGpuInstance_t gpuInstance, unsigned int profileId, const nvmlComputeInstancePlacement_t *placement, nvmlComputeInstance_t *computeInstance)
{
    TRACE("(%p, %u, %p, %p)\n", gpuInstance, profileId, placement, computeInstance);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlComputeInstanceDestroy(nvmlComputeInstance_t computeInstance)
{
    TRACE("(%p)\n", computeInstance);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetComputeInstances(nvmlGpuInstance_t gpuInstance, unsigned int profileId, nvmlComputeInstance_t *computeInstances, unsigned int *count)
{
    TRACE("(%p, %u, %p, %p)\n", gpuInstance, profileId, computeInstances, count);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlGpuInstanceGetComputeInstanceById(nvmlGpuInstance_t gpuInstance, unsigned int id, nvmlComputeInstance_t *computeInstance)
{
    TRACE("(%p, %u, %p)\n", gpuInstance, id, computeInstance);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlComputeInstanceGetInfo_v2(nvmlComputeInstance_t computeInstance, nvmlComputeInstanceInfo_t *info)
{
    TRACE("(%p, %p)\n", computeInstance, info);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceIsMigDeviceHandle(nvmlDevice_t device, unsigned int *isMigDevice)
{
    TRACE("(%p, %p)\n", device, isMigDevice);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstanceId(nvmlDevice_t device, unsigned int *id)
{
    TRACE("(%p, %p)\n", device, id);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetComputeInstanceId(nvmlDevice_t device, unsigned int *id)
{
    TRACE("(%p, %p)\n", device, id);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMaxMigDeviceCount(nvmlDevice_t device, unsigned int *count)
{
    TRACE("(%p, %p)\n", device, count);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMigDeviceHandleByIndex(nvmlDevice_t device, unsigned int index, nvmlDevice_t *migDevice)
{
    TRACE("(%p, %u, %p)\n", device, index, migDevice);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDeviceHandleFromMigDeviceHandle(nvmlDevice_t migDevice, nvmlDevice_t *device)
{
    TRACE("(%p, %p)\n", migDevice, device);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlGpmMetricsGet(nvmlGpmMetricsGet_t *metricsGet)
{
    struct nvmlGpmMetricsGet_params params = { metricsGet, 0 };

    TRACE("(%p)\n", metricsGet);

    return NVML_CALL(nvmlGpmMetricsGet, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpmSampleFree(nvmlGpmSample_t gpmSample)
{
    struct nvmlGpmSampleFree_params params = { gpmSample, 0 };

    TRACE("(%p)\n", gpmSample);

    return NVML_CALL(nvmlGpmSampleFree, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpmSampleAlloc(nvmlGpmSample_t *gpmSample)
{
    struct nvmlGpmSampleAlloc_params params = { gpmSample, 0 };

    TRACE("(%p)\n", gpmSample);

    return NVML_CALL(nvmlGpmSampleAlloc, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpmSampleGet(nvmlDevice_t device, nvmlGpmSample_t gpmSample)
{
    struct nvmlGpmSampleGet_params params = { device, gpmSample, 0 };

    TRACE("(%p, %p)\n", device, gpmSample);

    return NVML_CALL(nvmlGpmSampleGet, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpmMigSampleGet(nvmlDevice_t device, unsigned int gpuInstanceId, nvmlGpmSample_t gpmSample)
{
    struct nvmlGpmMigSampleGet_params params = { device, gpuInstanceId, gpmSample, 0 };

    TRACE("(%p, %u, %p)\n", device, gpuInstanceId, gpmSample);

    return NVML_CALL(nvmlGpmMigSampleGet, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpmQueryDeviceSupport(nvmlDevice_t device, nvmlGpmSupport_t *gpmSupport)
{
    struct nvmlGpmQueryDeviceSupport_params params = { device, gpmSupport, 0 };

    TRACE("(%p, %p)\n", device, gpmSupport);

    return NVML_CALL(nvmlGpmQueryDeviceSupport, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpmQueryIfStreamingEnabled(nvmlDevice_t device, unsigned int *state)
{
    struct nvmlGpmQueryIfStreamingEnabled_params params = { device, state, 0 };

    TRACE("(%p, %p)\n", device, state);

    return NVML_CALL(nvmlGpmQueryIfStreamingEnabled, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlGpmSetStreamingEnabled(nvmlDevice_t device, unsigned int state)
{
    struct nvmlGpmSetStreamingEnabled_params params = { device, state, 0 };

    TRACE("(%p, %u)\n", device, state);

    return NVML_CALL(nvmlGpmSetStreamingEnabled, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCapabilities(nvmlDevice_t device, nvmlDeviceCapabilities_t *caps)
{
    struct nvmlDeviceGetCapabilities_params params = { device, caps, 0 };

    TRACE("(%p, %p)\n", device, caps);

    return NVML_CALL(nvmlDeviceGetCapabilities, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceWorkloadPowerProfileGetProfilesInfo(nvmlDevice_t device, nvmlWorkloadPowerProfileProfilesInfo_t *profilesInfo)
{
    struct nvmlDeviceWorkloadPowerProfileGetProfilesInfo_params params = { device, profilesInfo, 0 };

    TRACE("(%p, %p)\n", device, profilesInfo);

    return NVML_CALL(nvmlDeviceWorkloadPowerProfileGetProfilesInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceWorkloadPowerProfileGetCurrentProfiles(nvmlDevice_t device, nvmlWorkloadPowerProfileCurrentProfiles_t *currentProfiles)
{
    struct nvmlDeviceWorkloadPowerProfileGetCurrentProfiles_params params = { device, currentProfiles, 0 };

    TRACE("(%p, %p)\n", device, currentProfiles);

    return NVML_CALL(nvmlDeviceWorkloadPowerProfileGetCurrentProfiles, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceWorkloadPowerProfileSetRequestedProfiles(nvmlDevice_t device, nvmlWorkloadPowerProfileRequestedProfiles_t *requestedProfiles)
{
    struct nvmlDeviceWorkloadPowerProfileSetRequestedProfiles_params params = { device, requestedProfiles, 0 };

    TRACE("(%p, %p)\n", device, requestedProfiles);

    return NVML_CALL(nvmlDeviceWorkloadPowerProfileSetRequestedProfiles, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceWorkloadPowerProfileClearRequestedProfiles(nvmlDevice_t device, nvmlWorkloadPowerProfileRequestedProfiles_t *requestedProfiles)
{
    struct nvmlDeviceWorkloadPowerProfileClearRequestedProfiles_params params = { device, requestedProfiles, 0 };

    TRACE("(%p, %p)\n", device, requestedProfiles);

    return NVML_CALL(nvmlDeviceWorkloadPowerProfileClearRequestedProfiles, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1(nvmlDevice_t device, nvmlWorkloadPowerProfileUpdateProfiles_v1_t *updateProfiles)
{
    struct nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1_params params = { device, updateProfiles, 0 };

    TRACE("(%p, %p)\n", device, updateProfiles);

    return NVML_CALL(nvmlDeviceWorkloadPowerProfileUpdateProfiles_v1, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDevicePowerSmoothingActivatePresetProfile(nvmlDevice_t device, nvmlPowerSmoothingProfile_t *profile)
{
    struct nvmlDevicePowerSmoothingActivatePresetProfile_params params = { device, profile, 0 };

    TRACE("(%p, %p)\n", device, profile);

    return NVML_CALL(nvmlDevicePowerSmoothingActivatePresetProfile, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDevicePowerSmoothingUpdatePresetProfileParam(nvmlDevice_t device, nvmlPowerSmoothingProfile_t *profile)
{
    struct nvmlDevicePowerSmoothingUpdatePresetProfileParam_params params = { device, profile, 0 };

    TRACE("(%p, %p)\n", device, profile);

    return NVML_CALL(nvmlDevicePowerSmoothingUpdatePresetProfileParam, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDevicePowerSmoothingSetState(nvmlDevice_t device, nvmlPowerSmoothingState_t *state)
{
    struct nvmlDevicePowerSmoothingSetState_params params = { device, state, 0 };

    TRACE("(%p, %p)\n", device, state);

    return NVML_CALL(nvmlDevicePowerSmoothingSetState, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts(nvmlDevice_t device, nvmlEccSramUniqueUncorrectedErrorCounts_t *errorCounts)
{
    struct nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts_params params = { device, errorCounts, 0 };

    TRACE("(%p, %p)\n", device, errorCounts);

    return NVML_CALL(nvmlDeviceGetSramUniqueUncorrectedEccErrorCounts, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceSetRusdSettings_v1(nvmlDevice_t device, nvmlRusdSettings_v1_t *settings)
{
    TRACE("(%p, %p)\n", device, settings);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlInit(void)
{
    nvmlReturn_t result;

    TRACE("()\n");

    return NVML_CALL(nvmlInit, &result)
        ? NVML_ERROR_UNKNOWN
        : result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetCount(unsigned int *deviceCount)
{
    struct nvmlDeviceGetCount_params params = { deviceCount, 0 };

    TRACE("(%p)\n", deviceCount);

    return NVML_CALL(nvmlDeviceGetCount, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHandleByIndex(unsigned int index, nvmlDevice_t *device)
{
    struct nvmlDeviceGetHandleByIndex_params params = { index, device, 0 };

    TRACE("(%u, %p)\n", index, device);

    return NVML_CALL(nvmlDeviceGetHandleByIndex, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetHandleByPciBusId(const char *pciBusId, nvmlDevice_t *device)
{
    struct nvmlDeviceGetHandleByPciBusId_params params = { pciBusId, device, 0 };

    TRACE("(%s, %p)\n", pciBusId, device);

    return NVML_CALL(nvmlDeviceGetHandleByPciBusId, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPciInfo(nvmlDevice_t device, nvmlPciInfo_t *pci)
{
    struct nvmlDeviceGetPciInfo_params params = { device, pci, 0 };

    TRACE("(%p, %p)\n", device, pci);

    return NVML_CALL(nvmlDeviceGetPciInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetPciInfo_v2(nvmlDevice_t device, nvmlPciInfo_t *pci)
{
    struct nvmlDeviceGetPciInfo_v2_params params = { device, pci, 0 };

    TRACE("(%p, %p)\n", device, pci);

    return NVML_CALL(nvmlDeviceGetPciInfo_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetNvLinkRemotePciInfo(nvmlDevice_t device, unsigned int link, nvmlPciInfo_t *pci)
{
    struct nvmlDeviceGetNvLinkRemotePciInfo_params params = { device, link, pci, 0 };

    TRACE("(%p, %u, %p)\n", device, link, pci);

    return NVML_CALL(nvmlDeviceGetNvLinkRemotePciInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGridLicensableFeatures(nvmlDevice_t device, nvmlGridLicensableFeatures_t *pGridLicensableFeatures)
{
    struct nvmlDeviceGetGridLicensableFeatures_params params = { device, pGridLicensableFeatures, 0 };

    TRACE("(%p, %p)\n", device, pGridLicensableFeatures);

    return NVML_CALL(nvmlDeviceGetGridLicensableFeatures, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGridLicensableFeatures_v2(nvmlDevice_t device, nvmlGridLicensableFeatures_t *pGridLicensableFeatures)
{
    struct nvmlDeviceGetGridLicensableFeatures_v2_params params = { device, pGridLicensableFeatures, 0 };

    TRACE("(%p, %p)\n", device, pGridLicensableFeatures);

    return NVML_CALL(nvmlDeviceGetGridLicensableFeatures_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGridLicensableFeatures_v3(nvmlDevice_t device, nvmlGridLicensableFeatures_t *pGridLicensableFeatures)
{
    struct nvmlDeviceGetGridLicensableFeatures_v3_params params = { device, pGridLicensableFeatures, 0 };

    TRACE("(%p, %p)\n", device, pGridLicensableFeatures);

    return NVML_CALL(nvmlDeviceGetGridLicensableFeatures_v3, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceRemoveGpu(nvmlPciInfo_t *pciInfo)
{
    TRACE("(%p)\n", pciInfo);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlEventSetWait(nvmlEventSet_t set, nvmlEventData_t * data, unsigned int timeoutms)
{
    struct nvmlEventSetWait_params params = { set, data, timeoutms, 0 };

    TRACE("(%p, %p, %u)\n", set, data, timeoutms);

    return NVML_CALL(nvmlEventSetWait, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetAttributes(nvmlDevice_t device, nvmlDeviceAttributes_t *attributes)
{
    TRACE("(%p, %p)\n", device, attributes);

    return NVML_ERROR_NOT_SUPPORTED;
}

nvmlReturn_t DECLDIR nvmlComputeInstanceGetInfo(nvmlComputeInstance_t computeInstance, nvmlComputeInstanceInfo_t *info)
{
    TRACE("(%p, %p)\n", computeInstance, info);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlDeviceGetComputeRunningProcesses(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v1_t *infos)
{
    struct nvmlDeviceGetComputeRunningProcesses_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetComputeRunningProcesses, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetComputeRunningProcesses_v2(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v2_t *infos)
{
    struct nvmlDeviceGetComputeRunningProcesses_v2_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetComputeRunningProcesses_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGraphicsRunningProcesses(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v1_t *infos)
{
    struct nvmlDeviceGetGraphicsRunningProcesses_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetGraphicsRunningProcesses, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGraphicsRunningProcesses_v2(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v2_t *infos)
{
    struct nvmlDeviceGetGraphicsRunningProcesses_v2_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetGraphicsRunningProcesses_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMPSComputeRunningProcesses(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v1_t *infos)
{
    struct nvmlDeviceGetMPSComputeRunningProcesses_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetMPSComputeRunningProcesses, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetMPSComputeRunningProcesses_v2(nvmlDevice_t device, unsigned int *infoCount, nvmlProcessInfo_v2_t *infos)
{
    struct nvmlDeviceGetMPSComputeRunningProcesses_v2_params params = { device, infoCount, infos, 0 };

    TRACE("(%p, %p, %p)\n", device, infoCount, infos);

    return NVML_CALL(nvmlDeviceGetMPSComputeRunningProcesses_v2, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetGpuInstancePossiblePlacements(nvmlDevice_t device, unsigned int profileId, nvmlGpuInstancePlacement_t *placements, unsigned int *count)
{
    TRACE("(%p, %u, %p, %p)\n", device, profileId, placements, count);

    return NVML_ERROR_NO_PERMISSION;
}

nvmlReturn_t DECLDIR nvmlVgpuInstanceGetLicenseInfo(nvmlVgpuInstance_t vgpuInstance, nvmlVgpuLicenseInfo_t *licenseInfo)
{
    struct nvmlVgpuInstanceGetLicenseInfo_params params = { vgpuInstance, licenseInfo, 0 };

    TRACE("(%u, %p)\n", vgpuInstance, licenseInfo);

    return NVML_CALL(nvmlVgpuInstanceGetLicenseInfo, &params)
        ? NVML_ERROR_UNKNOWN
        : params._result;
}

nvmlReturn_t DECLDIR nvmlDeviceGetDriverModel(nvmlDevice_t device, nvmlDriverModel_t *current, nvmlDriverModel_t *pending)
{
    nvmlReturn_t result;
    unsigned int index;

    TRACE("(%p, %p, %p)\n", device, current, pending);

    if (!current && !pending) return NVML_ERROR_INVALID_ARGUMENT;

    /* validate device */
    result = nvmlDeviceGetIndex(device, &index);

    if (result == NVML_SUCCESS)
    {
        if (current) *current = NVML_DRIVER_WDDM;
        if (pending) *pending = NVML_DRIVER_WDDM;
    }

    return result;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved)
{
    NTSTATUS status;

    TRACE("(%p, %lu, %p)\n", instance, (unsigned long)reason, reserved);

    switch (reason)
    {
        case DLL_PROCESS_ATTACH:
            DisableThreadLibraryCalls(instance);
            if ((status = __wine_init_unix_call()))
            {
                ERR("__wine_init_unix_call failed, status %lx\n", (unsigned long)status);
                return FALSE;
            }
            if ((status = NVML_CALL(attach, NULL)))
            {
                ERR("WINE_UNIX_CALL(attach) failed, status %lx\n", (unsigned long)status);
                return FALSE;
            }
            break;
        case DLL_PROCESS_DETACH:
            if (reserved)
                break;
            NVML_CALL(detach, NULL);
            break;
    }

    return TRUE;
}
