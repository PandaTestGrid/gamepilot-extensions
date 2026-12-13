#ifndef HAPPY_ANDROID_DAEMON_MALI_G71_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G71_METRICS_H

#include "mali_metric_base.h"

/** Mali G71 metrics generated from HTML reference. */


class G71_MaliGPUActiveCy : public MaliMetricBase {
public:
  G71_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G71_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G71_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G71_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragQueueUtil : public MaliMetricBase {
public:
  G71_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdBy : public MaliMetricBase {
public:
  G71_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusWrBy : public MaliMetricBase {
public:
  G71_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G71_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G71_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G71_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G71_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G71_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G71_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G71_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G71_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G71_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G71_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G71_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G71_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G71_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G71_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G71_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G71_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G71_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G71_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G71_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G71_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G71_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G71_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G71_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G71_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGPUPix : public MaliMetricBase {
public:
  G71_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragOverdraw : public MaliMetricBase {
public:
  G71_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G71_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G71_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragThroughputCy : public MaliMetricBase {
public:
  G71_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G71_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragActiveCy : public MaliMetricBase {
public:
  G71_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G71_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliCoreActiveCy : public MaliMetricBase {
public:
  G71_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliNonFragUtil : public MaliMetricBase {
public:
  G71_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragUtil : public MaliMetricBase {
public:
  G71_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G71_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliCoreUtil : public MaliMetricBase {
public:
  G71_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragRastPrim : public MaliMetricBase {
public:
  G71_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragRastQd : public MaliMetricBase {
public:
  G71_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragShadedQd : public MaliMetricBase {
public:
  G71_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G71_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G71_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G71_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G71_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G71_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G71_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G71_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G71_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G71_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G71_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G71_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G71_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G71_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragTransparentQd : public MaliMetricBase {
public:
  G71_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G71_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragPartWarpRate : public MaliMetricBase {
public:
  G71_MaliFragPartWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragTileKillRate : public MaliMetricBase {
public:
  G71_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliALUUtil : public MaliMetricBase {
public:
  G71_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliLSUtil : public MaliMetricBase {
public:
  G71_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliVarUtil : public MaliMetricBase {
public:
  G71_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexUtil : public MaliMetricBase {
public:
  G71_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliNonFragWarp : public MaliMetricBase {
public:
  G71_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragWarp : public MaliMetricBase {
public:
  G71_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragPartWarp : public MaliMetricBase {
public:
  G71_MaliFragPartWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliNonFragThread : public MaliMetricBase {
public:
  G71_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliFragThread : public MaliMetricBase {
public:
  G71_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G71_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliALUIssueCy : public MaliMetricBase {
public:
  G71_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliEngInstr : public MaliMetricBase {
public:
  G71_MaliEngInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G71_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliLSIssueCy : public MaliMetricBase {
public:
  G71_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliLSRdCy : public MaliMetricBase {
public:
  G71_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliLSWrCy : public MaliMetricBase {
public:
  G71_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliLSAtomic : public MaliMetricBase {
public:
  G71_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliVarIssueCy : public MaliMetricBase {
public:
  G71_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliVar16IssueCy : public MaliMetricBase {
public:
  G71_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliVar32IssueCy : public MaliMetricBase {
public:
  G71_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexSample : public MaliMetricBase {
public:
  G71_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTex3DInstr : public MaliMetricBase {
public:
  G71_MaliTex3DInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexCompressInstr : public MaliMetricBase {
public:
  G71_MaliTexCompressInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexMipInstr : public MaliMetricBase {
public:
  G71_MaliTexMipInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexTriInstr : public MaliMetricBase {
public:
  G71_MaliTexTriInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexIssueCy : public MaliMetricBase {
public:
  G71_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G71_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTex3DInstrRate : public MaliMetricBase {
public:
  G71_MaliTex3DInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexCompressInstrRate : public MaliMetricBase {
public:
  G71_MaliTexCompressInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexMipInstrRate : public MaliMetricBase {
public:
  G71_MaliTexMipInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexTriInstrRate : public MaliMetricBase {
public:
  G71_MaliTexTriInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTexCPI : public MaliMetricBase {
public:
  G71_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G71_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G71_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G71_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G71_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G71_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G71_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G71_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G71_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusOtherWrBy : public MaliMetricBase {
public:
  G71_MaliSCBusOtherWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G71_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G71_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G71_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G71_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G71_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G71_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G71_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G71_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G71_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G71_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G71_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G71_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G71_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G71_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G71Metrics : public GxxBase {
public:
  G71Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G71_METRICS_H
