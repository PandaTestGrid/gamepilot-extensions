#ifndef HAPPY_ANDROID_DAEMON_MALI_G31_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G31_METRICS_H

#include "mali_metric_base.h"

/** Mali G31 metrics generated from HTML reference. */


class G31_MaliGPUActiveCy : public MaliMetricBase {
public:
  G31_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G31_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G31_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G31_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragQueueUtil : public MaliMetricBase {
public:
  G31_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdBy : public MaliMetricBase {
public:
  G31_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusWrBy : public MaliMetricBase {
public:
  G31_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G31_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G31_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G31_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G31_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G31_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G31_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G31_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G31_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G31_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G31_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G31_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G31_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G31_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G31_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G31_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G31_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G31_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G31_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G31_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G31_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G31_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G31_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G31_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G31_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGPUPix : public MaliMetricBase {
public:
  G31_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragOverdraw : public MaliMetricBase {
public:
  G31_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G31_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G31_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragThroughputCy : public MaliMetricBase {
public:
  G31_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G31_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragActiveCy : public MaliMetricBase {
public:
  G31_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G31_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliCoreActiveCy : public MaliMetricBase {
public:
  G31_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliNonFragUtil : public MaliMetricBase {
public:
  G31_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragUtil : public MaliMetricBase {
public:
  G31_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G31_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliCoreUtil : public MaliMetricBase {
public:
  G31_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragRastPrim : public MaliMetricBase {
public:
  G31_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragRastQd : public MaliMetricBase {
public:
  G31_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragShadedQd : public MaliMetricBase {
public:
  G31_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G31_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G31_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G31_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G31_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G31_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G31_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G31_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G31_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G31_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G31_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G31_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G31_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G31_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragTransparentQd : public MaliMetricBase {
public:
  G31_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G31_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragPartWarpRate : public MaliMetricBase {
public:
  G31_MaliFragPartWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragTileKillRate : public MaliMetricBase {
public:
  G31_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliALUUtil : public MaliMetricBase {
public:
  G31_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliLSUtil : public MaliMetricBase {
public:
  G31_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliVarUtil : public MaliMetricBase {
public:
  G31_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexUtil : public MaliMetricBase {
public:
  G31_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliNonFragWarp : public MaliMetricBase {
public:
  G31_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragWarp : public MaliMetricBase {
public:
  G31_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragPartWarp : public MaliMetricBase {
public:
  G31_MaliFragPartWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliNonFragThread : public MaliMetricBase {
public:
  G31_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliFragThread : public MaliMetricBase {
public:
  G31_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G31_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliALUIssueCy : public MaliMetricBase {
public:
  G31_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliEngInstr : public MaliMetricBase {
public:
  G31_MaliEngInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G31_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliLSIssueCy : public MaliMetricBase {
public:
  G31_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliLSRdCy : public MaliMetricBase {
public:
  G31_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliLSWrCy : public MaliMetricBase {
public:
  G31_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliLSAtomic : public MaliMetricBase {
public:
  G31_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliVarIssueCy : public MaliMetricBase {
public:
  G31_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliVar16IssueCy : public MaliMetricBase {
public:
  G31_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliVar32IssueCy : public MaliMetricBase {
public:
  G31_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexSample : public MaliMetricBase {
public:
  G31_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexQuads : public MaliMetricBase {
public:
  G31_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexQuadPass : public MaliMetricBase {
public:
  G31_MaliTexQuadPass();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexQuadPassDescMiss : public MaliMetricBase {
public:
  G31_MaliTexQuadPassDescMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexQuadPassMip : public MaliMetricBase {
public:
  G31_MaliTexQuadPassMip();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexQuadPassTri : public MaliMetricBase {
public:
  G31_MaliTexQuadPassTri();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexIssueCy : public MaliMetricBase {
public:
  G31_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G31_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexCacheCompressFetchRate : public MaliMetricBase {
public:
  G31_MaliTexCacheCompressFetchRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexMipInstrRate : public MaliMetricBase {
public:
  G31_MaliTexMipInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexTriInstrRate : public MaliMetricBase {
public:
  G31_MaliTexTriInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexCPI : public MaliMetricBase {
public:
  G31_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexCacheUtil : public MaliMetricBase {
public:
  G31_MaliTexCacheUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexCacheLookup : public MaliMetricBase {
public:
  G31_MaliTexCacheLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexCacheFetch : public MaliMetricBase {
public:
  G31_MaliTexCacheFetch();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTexCacheCompressFetch : public MaliMetricBase {
public:
  G31_MaliTexCacheCompressFetch();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G31_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G31_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G31_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G31_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G31_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G31_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G31_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G31_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G31_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G31_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G31_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G31_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G31_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G31_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G31_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G31_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G31_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G31_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G31_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G31_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G31_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G31_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G31Metrics : public GxxBase {
public:
  G31Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G31_METRICS_H
