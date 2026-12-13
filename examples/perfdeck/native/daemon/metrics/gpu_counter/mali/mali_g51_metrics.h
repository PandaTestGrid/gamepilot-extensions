#ifndef HAPPY_ANDROID_DAEMON_MALI_G51_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G51_METRICS_H

#include "mali_metric_base.h"

/** Mali G51 metrics generated from HTML reference. */


class G51_MaliGPUActiveCy : public MaliMetricBase {
public:
  G51_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G51_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G51_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G51_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragQueueUtil : public MaliMetricBase {
public:
  G51_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdBy : public MaliMetricBase {
public:
  G51_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusWrBy : public MaliMetricBase {
public:
  G51_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G51_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G51_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G51_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G51_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G51_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G51_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G51_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G51_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G51_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G51_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G51_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G51_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G51_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G51_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G51_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G51_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G51_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G51_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G51_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G51_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G51_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G51_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G51_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G51_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGPUPix : public MaliMetricBase {
public:
  G51_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragOverdraw : public MaliMetricBase {
public:
  G51_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G51_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G51_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragThroughputCy : public MaliMetricBase {
public:
  G51_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G51_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragActiveCy : public MaliMetricBase {
public:
  G51_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G51_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliCoreActiveCy : public MaliMetricBase {
public:
  G51_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliNonFragUtil : public MaliMetricBase {
public:
  G51_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragUtil : public MaliMetricBase {
public:
  G51_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G51_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliCoreUtil : public MaliMetricBase {
public:
  G51_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragRastPrim : public MaliMetricBase {
public:
  G51_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragRastQd : public MaliMetricBase {
public:
  G51_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragShadedQd : public MaliMetricBase {
public:
  G51_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G51_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G51_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G51_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G51_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G51_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G51_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G51_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G51_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G51_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G51_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G51_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G51_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G51_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragTransparentQd : public MaliMetricBase {
public:
  G51_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G51_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragPartWarpRate : public MaliMetricBase {
public:
  G51_MaliFragPartWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragTileKillRate : public MaliMetricBase {
public:
  G51_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliALUUtil : public MaliMetricBase {
public:
  G51_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliLSUtil : public MaliMetricBase {
public:
  G51_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliVarUtil : public MaliMetricBase {
public:
  G51_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexUtil : public MaliMetricBase {
public:
  G51_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliNonFragWarp : public MaliMetricBase {
public:
  G51_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragWarp : public MaliMetricBase {
public:
  G51_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragPartWarp : public MaliMetricBase {
public:
  G51_MaliFragPartWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliNonFragThread : public MaliMetricBase {
public:
  G51_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliFragThread : public MaliMetricBase {
public:
  G51_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G51_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliALUIssueCy : public MaliMetricBase {
public:
  G51_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliEngInstr : public MaliMetricBase {
public:
  G51_MaliEngInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G51_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliLSIssueCy : public MaliMetricBase {
public:
  G51_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliLSRdCy : public MaliMetricBase {
public:
  G51_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliLSWrCy : public MaliMetricBase {
public:
  G51_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliLSAtomic : public MaliMetricBase {
public:
  G51_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliVarIssueCy : public MaliMetricBase {
public:
  G51_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliVar16IssueCy : public MaliMetricBase {
public:
  G51_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliVar32IssueCy : public MaliMetricBase {
public:
  G51_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexSample : public MaliMetricBase {
public:
  G51_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexQuads : public MaliMetricBase {
public:
  G51_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexQuadPass : public MaliMetricBase {
public:
  G51_MaliTexQuadPass();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexQuadPassDescMiss : public MaliMetricBase {
public:
  G51_MaliTexQuadPassDescMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexQuadPassMip : public MaliMetricBase {
public:
  G51_MaliTexQuadPassMip();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexQuadPassTri : public MaliMetricBase {
public:
  G51_MaliTexQuadPassTri();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexIssueCy : public MaliMetricBase {
public:
  G51_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G51_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexCacheCompressFetchRate : public MaliMetricBase {
public:
  G51_MaliTexCacheCompressFetchRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexMipInstrRate : public MaliMetricBase {
public:
  G51_MaliTexMipInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexTriInstrRate : public MaliMetricBase {
public:
  G51_MaliTexTriInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexCPI : public MaliMetricBase {
public:
  G51_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexCacheUtil : public MaliMetricBase {
public:
  G51_MaliTexCacheUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexCacheLookup : public MaliMetricBase {
public:
  G51_MaliTexCacheLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexCacheFetch : public MaliMetricBase {
public:
  G51_MaliTexCacheFetch();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTexCacheCompressFetch : public MaliMetricBase {
public:
  G51_MaliTexCacheCompressFetch();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G51_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G51_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G51_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G51_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G51_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G51_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G51_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G51_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G51_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G51_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G51_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G51_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G51_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G51_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G51_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G51_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G51_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G51_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G51_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G51_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G51_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G51_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G51Metrics : public GxxBase {
public:
  G51Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G51_METRICS_H
