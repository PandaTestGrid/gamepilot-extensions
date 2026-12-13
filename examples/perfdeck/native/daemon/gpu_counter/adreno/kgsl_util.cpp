#include "kgsl_util.h"

#include <cstring>
#include <map>

namespace {

// 0~38: msm_kgsl.h 定义的标准 group
// 39~56: Kernel::Block::Block() 找到
const std::map<std::string, int> kGroupTable = {
    {"CP", 0},
    {"RBBM", 1},
    {"PC", 2},
    {"VFD", 3},
    {"HLSQ", 4},
    {"VPC", 5},
    {"TSE", 6},
    {"RAS", 7},
    {"UCHE", 8},
    {"TP", 9},
    {"SP", 10},
    {"RB", 11},
    {"PWR", 12},
    {"VBIF", 13},
    {"VBIF_PWR", 14},
    {"MH", 15},
    {"PA_SU", 16},
    {"SQ", 17},
    {"SX", 18},
    {"TCF", 19},
    {"TCM", 20},
    {"TCR", 21},
    {"L2", 22},
    {"VSC", 23},
    {"CCU", 24},
    {"LRZ", 25},
    {"CMP", 26},
    {"ALWAYSON", 27},
    {"SP_PWR", 28},
    {"TP_PWR", 29},
    {"RB_PWR", 30},
    {"CCU_PWR", 31},
    {"UCHE_PWR", 32},
    {"CP_PWR", 33},
    {"GPMU_PWR", 34},
    {"ALWAYSON_PWR", 35},
    {"GLC", 36},
    {"FCHE", 37},
    {"MHUB", 38},
    {"GMU_XOCLK", 39},
    {"GMU_GMUCLK", 40},
    {"GMU_PERF", 41},
    {"SW", 42},
    {"UFC", 43},
    {"BV_CP", 44},
    {"BV_PC", 45},
    {"BV_VFD", 46},
    {"BV_VPC", 47},
    {"BV_TP", 48},
    {"BV_SP", 49},
    {"BV_UFC", 50},
    {"BV_TSE", 51},
    {"BV_RAS", 52},
    {"BV_LRZ", 53},
    {"BV_HLSQ", 54},
    {"BV_CCU", 55},
    {"BV_RB", 56},

    // 特殊处理
    {"GBIF", 13},
    {"GBIF_PWR", 14},
};

// core::DeviceID::DeviceID
const std::map<std::string, int> kDeviceTable = {
    {"A605", 1},
    {"A608", 2},
    {"A610", 3},
    {"A611", 4},
    {"A612", 5},
    {"A613", 6},
    {"A615", 7},
    {"A616", 8},
    {"A618", 9},
    {"A619", 10},
    {"A620", 11},
    {"A621", 12},
    {"A622", 13},
    {"A623", 14},
    {"A630", 15},
    {"A635", 16},
    {"A640", 17},
    {"A642", 18},
    {"A642L", 19},
    {"A643", 20},
    {"A644", 21},
    {"A645", 22},
    {"A649", 23},
    {"A650", 24},
    {"A660", 25},
    {"A662", 26},
    {"A663", 27},
    {"A680", 28},
    {"A690", 29},
    {"A702", 30},
    {"A710", 31},
    {"A720", 32},
    {"A721", 33},
    {"A723", 34},
    {"A725", 35},
    {"A726", 36},
    {"C312", 37},
    {"A735", 38},
    {"A730", 39},
    {"A740", 40},
    {"A741", 41},
    {"A750", 42},
    {"A753", 43},
    {"A810", 44},
    {"A811", 45},
    {"A812", 46},
    {"A825", 47},
    {"A829", 48},
    {"A821", 49},
    {"A845", 50},
    {"A830", 51},
    {"A831", 52},
    {"A840", 53},
    {"A835", 54},
    {"A850", 55},
    {"A860", 56},
    {"A600", 57},
    {"A880", 58},
    {"Adreno (TM) 605", 1},
    {"Adreno (TM) 608", 2},
    {"Adreno (TM) 610", 3},
    {"Adreno (TM) 611", 4},
    {"Adreno (TM) 612", 5},
    {"Adreno (TM) 613", 6},
    {"Adreno (TM) 615", 7},
    {"Adreno (TM) 616", 8},
    {"Adreno (TM) 618", 9},
    {"Adreno (TM) 619", 10},
    {"Adreno (TM) 620", 11},
    {"Adreno (TM) 621", 12},
    {"Adreno (TM) 622", 13},
    {"Adreno (TM) 623", 14},
    {"Adreno (TM) 630", 15},
    {"Adreno (TM) 635", 16},
    {"Adreno (TM) 640", 17},
    {"Adreno (TM) 642", 18},
    {"Adreno (TM) 642L", 19},
    {"Adreno (TM) 643", 20},
    {"Adreno (TM) 644", 21},
    {"Adreno (TM) 645", 22},
    {"Adreno (TM) 649", 23},
    {"Adreno (TM) 650", 24},
    {"Adreno (TM) 660", 25},
    {"Adreno (TM) 662", 26},
    {"Adreno (TM) 663", 27},
    {"Adreno (TM) 680", 28},
    {"Adreno (TM) 690", 29},
    {"Adreno (TM) 702", 30},
    {"Adreno (TM) 710", 31},
    {"Adreno (TM) 720", 32},
    {"Adreno (TM) 721", 33},
    {"Adreno (TM) 723", 34},
    {"Adreno (TM) 725", 35},
    {"Adreno (TM) 726", 36},
    {"Adreno (TM) 312", 37},
    {"Adreno (TM) 735", 38},
    {"Adreno (TM) 730", 39},
    {"Adreno (TM) 740", 40},
    {"Adreno (TM) 741", 41},
    {"Adreno (TM) 750", 42},
    {"Adreno (TM) 753", 43},
    {"Adreno (TM) 810", 44},
    {"Qualcomm(R) Adreno(TM) 810", 44},
    {"Adreno (TM) 811", 45},
    {"Adreno (TM) 812", 46},
    {"Adreno (TM) 825", 47},
    {"Qualcomm(R) Adreno(TM) 825", 47},
    {"Adreno (TM) 829", 48},
    {"Qualcomm(R) Adreno(TM) 829", 48},
    {"Adreno (TM) 821", 49},
    {"Qualcomm(R) Adreno(TM) 821", 49},
    {"Adreno (TM) 845", 50},
    {"Qualcomm(R) Adreno(TM) 845", 50},
    {"Adreno (TM) 830", 51},
    {"Qualcomm(R) Adreno(TM) 830", 51},
    {"Adreno (TM) 831", 52},
    {"Qualcomm(R) Adreno(TM) 831", 52},
    {"Adreno (TM) 840", 53},
    {"Adreno (TM) 835", 54},
    {"Adreno (TM) 850", 55},
    {"Adreno (TM) 860", 56},
    {"Adreno (TM) 600", 57},
    {"Adreno (TM) 880", 58},
};

} // namespace

int group_name_to_id(const std::string &group_name) {
  auto it = kGroupTable.find(group_name);
  if (it != kGroupTable.end()) {
    return it->second;
  }
  return -1;
}

int device_id(const std::string &device_name) {
  auto it = kDeviceTable.find(device_name);
  if (it != kDeviceTable.end()) {
    return it->second;
  }
  return 0;
}

AdrenoFamily device_family(int id) {
  if (id <= 0 || id > 58)
    return AdrenoFamily::unknown;
  if (id == 30)
    return AdrenoFamily::a7v;
  if (id <= 29)
    return AdrenoFamily::a6x;
  if (id <= 43)
    return AdrenoFamily::a7x;
  return AdrenoFamily::a8x;
}
