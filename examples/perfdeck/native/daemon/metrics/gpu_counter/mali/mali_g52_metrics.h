#ifndef HAPPY_ANDROID_DAEMON_MALI_G52_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G52_METRICS_H

#include "mali_metric_base.h"

/** Mali G52 metrics generated from HTML reference. */


class G52_MaliGPUActiveCy : public MaliMetricBase {
public:
  G52_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G52_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G52_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G52_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragQueueUtil : public MaliMetricBase {
public:
  G52_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdBy : public MaliMetricBase {
public:
  G52_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusWrBy : public MaliMetricBase {
public:
  G52_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G52_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G52_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G52_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G52_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G52_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G52_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G52_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G52_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G52_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G52_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G52_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G52_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G52_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G52_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G52_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G52_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G52_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G52_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G52_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G52_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G52_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G52_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G52_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G52_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGPUPix : public MaliMetricBase {
public:
  G52_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragOverdraw : public MaliMetricBase {
public:
  G52_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G52_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G52_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragThroughputCy : public MaliMetricBase {
public:
  G52_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G52_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragActiveCy : public MaliMetricBase {
public:
  G52_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G52_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliCoreActiveCy : public MaliMetricBase {
public:
  G52_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliNonFragUtil : public MaliMetricBase {
public:
  G52_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragUtil : public MaliMetricBase {
public:
  G52_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G52_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliCoreUtil : public MaliMetricBase {
public:
  G52_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragRastPrim : public MaliMetricBase {
public:
  G52_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragRastQd : public MaliMetricBase {
public:
  G52_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragShadedQd : public MaliMetricBase {
public:
  G52_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G52_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G52_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G52_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G52_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G52_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G52_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G52_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G52_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G52_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G52_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G52_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G52_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G52_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragTransparentQd : public MaliMetricBase {
public:
  G52_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G52_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragPartWarpRate : public MaliMetricBase {
public:
  G52_MaliFragPartWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragTileKillRate : public MaliMetricBase {
public:
  G52_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliALUUtil : public MaliMetricBase {
public:
  G52_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliLSUtil : public MaliMetricBase {
public:
  G52_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliVarUtil : public MaliMetricBase {
public:
  G52_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexUtil : public MaliMetricBase {
public:
  G52_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliNonFragWarp : public MaliMetricBase {
public:
  G52_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragWarp : public MaliMetricBase {
public:
  G52_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliCoreFullWarp : public MaliMetricBase {
public:
  G52_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragPartWarp : public MaliMetricBase {
public:
  G52_MaliFragPartWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G52_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliNonFragThread : public MaliMetricBase {
public:
  G52_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliFragThread : public MaliMetricBase {
public:
  G52_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G52_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G52_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G52_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliALUIssueCy : public MaliMetricBase {
public:
  G52_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliEngInstr : public MaliMetricBase {
public:
  G52_MaliEngInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G52_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliLSIssueCy : public MaliMetricBase {
public:
  G52_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliLSRdCy : public MaliMetricBase {
public:
  G52_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliLSWrCy : public MaliMetricBase {
public:
  G52_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliLSAtomic : public MaliMetricBase {
public:
  G52_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliVarIssueCy : public MaliMetricBase {
public:
  G52_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliVar16IssueCy : public MaliMetricBase {
public:
  G52_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliVar32IssueCy : public MaliMetricBase {
public:
  G52_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexSample : public MaliMetricBase {
public:
  G52_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexQuads : public MaliMetricBase {
public:
  G52_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexQuadPass : public MaliMetricBase {
public:
  G52_MaliTexQuadPass();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexQuadPassDescMiss : public MaliMetricBase {
public:
  G52_MaliTexQuadPassDescMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexQuadPassMip : public MaliMetricBase {
public:
  G52_MaliTexQuadPassMip();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexQuadPassTri : public MaliMetricBase {
public:
  G52_MaliTexQuadPassTri();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexIssueCy : public MaliMetricBase {
public:
  G52_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G52_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexCacheCompressFetchRate : public MaliMetricBase {
public:
  G52_MaliTexCacheCompressFetchRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexMipInstrRate : public MaliMetricBase {
public:
  G52_MaliTexMipInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexTriInstrRate : public MaliMetricBase {
public:
  G52_MaliTexTriInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexCPI : public MaliMetricBase {
public:
  G52_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexCacheUtil : public MaliMetricBase {
public:
  G52_MaliTexCacheUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexCacheLookup : public MaliMetricBase {
public:
  G52_MaliTexCacheLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexCacheFetch : public MaliMetricBase {
public:
  G52_MaliTexCacheFetch();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTexCacheCompressFetch : public MaliMetricBase {
public:
  G52_MaliTexCacheCompressFetch();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G52_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G52_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G52_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G52_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G52_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G52_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G52_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G52_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G52_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G52_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G52_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G52_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G52_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G52_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G52_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G52_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G52_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G52_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G52_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G52_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G52_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G52_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G52Metrics : public GxxBase {
public:
  G52Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G52_METRICS_H
