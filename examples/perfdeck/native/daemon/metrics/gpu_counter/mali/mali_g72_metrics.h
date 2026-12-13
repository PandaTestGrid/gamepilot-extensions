#ifndef HAPPY_ANDROID_DAEMON_MALI_G72_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G72_METRICS_H

#include "mali_metric_base.h"

/** Mali G72 metrics generated from HTML reference. */


class G72_MaliGPUActiveCy : public MaliMetricBase {
public:
  G72_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G72_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G72_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G72_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragQueueUtil : public MaliMetricBase {
public:
  G72_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdBy : public MaliMetricBase {
public:
  G72_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusWrBy : public MaliMetricBase {
public:
  G72_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G72_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G72_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G72_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G72_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G72_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G72_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G72_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G72_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G72_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G72_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G72_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G72_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G72_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G72_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G72_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G72_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G72_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G72_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G72_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G72_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G72_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G72_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G72_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G72_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGPUPix : public MaliMetricBase {
public:
  G72_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragOverdraw : public MaliMetricBase {
public:
  G72_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G72_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G72_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragThroughputCy : public MaliMetricBase {
public:
  G72_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G72_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragActiveCy : public MaliMetricBase {
public:
  G72_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G72_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliCoreActiveCy : public MaliMetricBase {
public:
  G72_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliNonFragUtil : public MaliMetricBase {
public:
  G72_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragUtil : public MaliMetricBase {
public:
  G72_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G72_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliCoreUtil : public MaliMetricBase {
public:
  G72_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragRastPrim : public MaliMetricBase {
public:
  G72_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragRastQd : public MaliMetricBase {
public:
  G72_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragShadedQd : public MaliMetricBase {
public:
  G72_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G72_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G72_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G72_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G72_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G72_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G72_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G72_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G72_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G72_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G72_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G72_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G72_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G72_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragTransparentQd : public MaliMetricBase {
public:
  G72_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G72_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragPartWarpRate : public MaliMetricBase {
public:
  G72_MaliFragPartWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragTileKillRate : public MaliMetricBase {
public:
  G72_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliALUUtil : public MaliMetricBase {
public:
  G72_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliLSUtil : public MaliMetricBase {
public:
  G72_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliVarUtil : public MaliMetricBase {
public:
  G72_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexUtil : public MaliMetricBase {
public:
  G72_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliNonFragWarp : public MaliMetricBase {
public:
  G72_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragWarp : public MaliMetricBase {
public:
  G72_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragPartWarp : public MaliMetricBase {
public:
  G72_MaliFragPartWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliNonFragThread : public MaliMetricBase {
public:
  G72_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliFragThread : public MaliMetricBase {
public:
  G72_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G72_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliALUIssueCy : public MaliMetricBase {
public:
  G72_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliEngInstr : public MaliMetricBase {
public:
  G72_MaliEngInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G72_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliLSIssueCy : public MaliMetricBase {
public:
  G72_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliLSRdCy : public MaliMetricBase {
public:
  G72_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliLSWrCy : public MaliMetricBase {
public:
  G72_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliLSAtomic : public MaliMetricBase {
public:
  G72_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliVarIssueCy : public MaliMetricBase {
public:
  G72_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliVar16IssueCy : public MaliMetricBase {
public:
  G72_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliVar32IssueCy : public MaliMetricBase {
public:
  G72_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexSample : public MaliMetricBase {
public:
  G72_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTex3DInstr : public MaliMetricBase {
public:
  G72_MaliTex3DInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexCompressInstr : public MaliMetricBase {
public:
  G72_MaliTexCompressInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexMipInstr : public MaliMetricBase {
public:
  G72_MaliTexMipInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexTriInstr : public MaliMetricBase {
public:
  G72_MaliTexTriInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexIssueCy : public MaliMetricBase {
public:
  G72_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G72_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTex3DInstrRate : public MaliMetricBase {
public:
  G72_MaliTex3DInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexCompressInstrRate : public MaliMetricBase {
public:
  G72_MaliTexCompressInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexMipInstrRate : public MaliMetricBase {
public:
  G72_MaliTexMipInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexTriInstrRate : public MaliMetricBase {
public:
  G72_MaliTexTriInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTexCPI : public MaliMetricBase {
public:
  G72_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G72_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G72_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G72_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G72_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G72_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G72_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G72_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G72_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusOtherWrBy : public MaliMetricBase {
public:
  G72_MaliSCBusOtherWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G72_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G72_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G72_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G72_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G72_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G72_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G72_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G72_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G72_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G72_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G72_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G72_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G72_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G72_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G72Metrics : public GxxBase {
public:
  G72Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G72_METRICS_H
