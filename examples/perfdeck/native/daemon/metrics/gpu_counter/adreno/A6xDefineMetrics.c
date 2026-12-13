__int64 __fastcall hwl::A6x::defineMetrics(hwl::A6x *this) {
  int v1;                                                          // w1
  __int64 v3;                                                      // x0
  hwl::MetricsMonitor *v4;                                         // x21
  hwl::Label *v5;                                                  // x20
  hwl::MetricsMonitor *v6;                                         // x21
  hwl::Metric *v7;                                                 // x20
  int v8;                                                          // w2
  int v9;                                                          // w3
  int v10;                                                         // w4
  int v11;                                                         // w5
  int v12;                                                         // w6
  int v13;                                                         // w7
  hwl::MetricsMonitor *v14;                                        // x24
  hwl::Metric *v15;                                                // x22
  __int64 v16;                                                     // x21
  const char *v17;                                                 // x25
  hwl::MetricsMonitor *v18;                                        // x24
  hwl::Metric *v19;                                                // x22
  __int64 v20;                                                     // x27
  hwl::MetricsMonitor *v21;                                        // x24
  hwl::Metric *v22;                                                // x22
  __int64 v23;                                                     // x25
  hwl::MetricsMonitor *v24;                                        // x23
  hwl::Metric *v25;                                                // x22
  int v26;                                                         // w2
  int v27;                                                         // w3
  int v28;                                                         // w4
  int v29;                                                         // w5
  int v30;                                                         // w6
  int v31;                                                         // w7
  hwl::MetricsMonitor *v32;                                        // x23
  hwl::Label *v33;                                                 // x22
  hwl::MetricsMonitor *v34;                                        // x23
  hwl::Metric *v35;                                                // x22
  __int64 v36;                                                     // x24
  hwl::MetricsMonitor *v37;                                        // x24
  hwl::Metric *v38;                                                // x23
  __int64 v39;                                                     // x22
  hwl::MetricsMonitor *v40;                                        // x25
  hwl::Metric *v41;                                                // x24
  __int64 v42;                                                     // x23
  hwl::MetricsMonitor *v43;                                        // x27
  hwl::Metric *v44;                                                // x24
  __int64 v45;                                                     // x25
  hwl::MetricsMonitor *v46;                                        // x27
  hwl::Metric *v47;                                                // x25
  __int64 v48;                                                     // x24
  hwl::Metric *v49;                                                // x25
  __int64 v50;                                                     // x27
  hwl::Metric *v51;                                                // x25
  __int64 v52;                                                     // x27
  hwl::MetricsMonitor *v53;                                        // x27
  hwl::Label *v54;                                                 // x25
  hwl::MetricsMonitor *v55;                                        // x27
  hwl::Metric *v56;                                                // x25
  int v57;                                                         // w2
  int v58;                                                         // w3
  int v59;                                                         // w4
  int v60;                                                         // w5
  int v61;                                                         // w6
  int v62;                                                         // w7
  hwl::Metric *v63;                                                // x25
  __int64 v64;                                                     // x27
  hwl::Metric *v65;                                                // x25
  hwl::Metric *v66;                                                // x25
  hwl::Metric *v67;                                                // x25
  int v68;                                                         // w2
  int v69;                                                         // w3
  int v70;                                                         // w4
  int v71;                                                         // w5
  int v72;                                                         // w6
  int v73;                                                         // w7
  hwl::Metric *v74;                                                // x25
  hwl::MetricsMonitor *v75;                                        // x27
  hwl::Label *v76;                                                 // x25
  hwl::MetricsMonitor *v77;                                        // x27
  hwl::Metric *v78;                                                // x25
  int v79;                                                         // w2
  int v80;                                                         // w3
  int v81;                                                         // w4
  int v82;                                                         // w5
  int v83;                                                         // w6
  int v84;                                                         // w7
  hwl::Metric *v85;                                                // x1
  int v86;                                                         // w25
  hwl::MetricsMonitor *v87;                                        // x28
  _anonymous_namespace_::PercentShadersBusy *v88;                  // x27
  __int64 v89;                                                     // x0
  hwl::Metric *v90;                                                // x27
  __int64 v91;                                                     // x28
  hwl::MetricsMonitor *v92;                                        // x28
  _anonymous_namespace_::VerticesShadedPerSecond *v93;             // x27
  hwl::MetricsMonitor *v94;                                        // x28
  _anonymous_namespace_::FragmentsShadedPerSecond *v95;            // x27
  hwl::MetricsMonitor *v96;                                        // x28
  _anonymous_namespace_::VertexInstructionsPerSecond *v97;         // x27
  hwl::MetricsMonitor *v98;                                        // x28
  _anonymous_namespace_::FragmentInstructionsPerSecond *v99;       // x27
  hwl::MetricsMonitor *v100;                                       // x28
  _anonymous_namespace_::FragmentALUInstructionsPerSec_Full *v101; // x27
  hwl::MetricsMonitor *v102;                                       // x28
  _anonymous_namespace_::FragmentALUInstructionsPerSec_Half *v103; // x27
  hwl::MetricsMonitor *v104;                                       // x28
  _anonymous_namespace_::FragmentInterpolationInstructionsPerSecond
      *v105;                                                           // x27
  hwl::MetricsMonitor *v106;                                           // x28
  _anonymous_namespace_::FragmentEFUInstructionsPerSecond *v107;       // x27
  hwl::Metric *v108;                                                   // x27
  __int64 v109;                                                        // x28
  hwl::MetricsMonitor *v110;                                           // x28
  _anonymous_namespace_::TexturesPerFragment *v111;                    // x27
  hwl::MetricsMonitor *v112;                                           // x28
  _anonymous_namespace_::ALUPerVertex *v113;                           // x27
  hwl::MetricsMonitor *v114;                                           // x28
  _anonymous_namespace_::ALUPerFragment *v115;                         // x27
  hwl::Metric *v116;                                                   // x27
  __int64 v117;                                                        // x28
  hwl::Metric *v118;                                                   // x27
  __int64 v119;                                                        // x28
  hwl::Metric *v120;                                                   // x27
  __int64 v121;                                                        // x28
  hwl::MetricsMonitor *v122;                                           // x28
  _anonymous_namespace_::PercentTimeShadingFragments *v123;            // x27
  hwl::MetricsMonitor *v124;                                           // x28
  _anonymous_namespace_::PercentTimeShadingVertices *v125;             // x27
  hwl::MetricsMonitor *v126;                                           // x28
  _anonymous_namespace_::PercentTimeCompute *v127;                     // x27
  hwl::MetricsMonitor *v128;                                           // x28
  _anonymous_namespace_::PercentShaderALUCapacityUtilized *v129;       // x27
  hwl::MetricsMonitor *v130;                                           // x28
  _anonymous_namespace_::PercentKernelALUCapacityUtilized *v131;       // x27
  hwl::Metric *v132;                                                   // x27
  __int64 v133;                                                        // x28
  hwl::Metric *v134;                                                   // x27
  __int64 v135;                                                        // x28
  hwl::Metric *v136;                                                   // x27
  __int64 v137;                                                        // x28
  hwl::Metric *v138;                                                   // x27
  __int64 v139;                                                        // x28
  hwl::Metric *v140;                                                   // x27
  __int64 v141;                                                        // x28
  double v142;                                                         // d0
  hwl::Metric *v143;                                                   // x27
  __int64 v144;                                                        // x28
  hwl::Metric *v145;                                                   // x27
  __int64 v146;                                                        // x28
  hwl::MetricsMonitor *v147;                                           // x26
  hwl::Label *v148;                                                    // x27
  hwl::MetricsMonitor *v149;                                           // x26
  _anonymous_namespace_::ReadTotalBW *v150;                            // x27
  hwl::MetricsMonitor *v151;                                           // x26
  _anonymous_namespace_::WriteTotalBW *v152;                           // x27
  hwl::MetricsMonitor *v153;                                           // x26
  _anonymous_namespace_::TextureMemoryReadBW_BytesPerSecond *v154;     // x27
  hwl::MetricsMonitor *v155;                                           // x26
  _anonymous_namespace_::UBWCTextureMemoryReadBW_BytesPerSecond *v156; // x27
  hwl::MetricsMonitor *v157;                                           // x26
  _anonymous_namespace_::VertexMemoryRead_BytesPerSecond *v158;        // x27
  hwl::MetricsMonitor *v159;                                           // x26
  _anonymous_namespace_::SPMemoryRead_BytesPerSecond *v160;            // x27
  hwl::Metric *v161;                                                   // x26
  __int64 v162;                                                        // x27
  hwl::Metric *v163;                                                   // x26
  __int64 v164;                                                        // x27
  hwl::MetricsMonitor *v165;                                           // x26
  _anonymous_namespace_::VisStreamWrites_BytesPersec *v166;            // x28
  hwl::MetricsMonitor *v167;                                           // x28
  _anonymous_namespace_::AvgMemoryLatencyCycles *v168;                 // x27
  hwl::MetricsMonitor *v169;                                           // x28
  hwl::Label *v170;                                                    // x26
  hwl::MetricsMonitor *v171;                                           // x28
  _anonymous_namespace_::PreemptionsPerSecond *v172;                   // x27
  hwl::MetricsMonitor *v173;                                           // x28
  _anonymous_namespace_::AvgPreemptionDelay *v174;                     // x26
  hwl::MetricsMonitor *v175;                                           // x28
  _anonymous_namespace_::AvgPreemptionSaveTime *v176;                  // x27
  hwl::MetricsMonitor *v177;                                           // x28
  _anonymous_namespace_::AvgPreemptionRestoreTime *v178;               // x26
  hwl::MetricsMonitor *v179;                                           // x28
  hwl::Label *v180;                                                    // x27
  hwl::MetricsMonitor *v181;                                           // x28
  _anonymous_namespace_::PercentComputeKernelLoadCycles *v182;         // x26
  hwl::Metric *v183;                                                   // x26
  __int64 v184;                                                        // x28
  double v185;                                                         // d0
  hwl::Metric *v186;                                                   // x26
  __int64 v187;                                                        // x28
  double v188;                                                         // d0
  hwl::Metric *v189;                                                   // x26
  __int64 v190;                                                        // x28
  hwl::Metric *v191;                                                   // x26
  __int64 v192;                                                        // x28
  hwl::Metric *v193;                                                   // x26
  __int64 v194;                                                        // x28
  hwl::Metric *v195;                                                   // x26
  __int64 v196;                                                        // x28
  hwl::Metric *v197;                                                   // x26
  __int64 v198;                                                        // x28
  hwl::Metric *v199;                                                   // x26
  __int64 v200;                                                        // x28
  hwl::Metric *v201;                                                   // x26
  __int64 v202;                                                        // x28
  hwl::MetricsMonitor *v203;                                           // x26
  _anonymous_namespace_::AvgLoadStoreInstructionsPerCycle *v204;       // x28
  hwl::Metric *v205;                                                   // x26
  __int64 v206;                                                        // x28
  hwl::Metric *v207;                                                   // x22
  __int64 v208;                                                        // x28
  hwl::MetricsMonitor *v209;                                           // x26
  hwl::Metric *v210;                                                   // x22
  __int64 v211;                                                        // x28
  hwl::MetricsMonitor *v212;                                           // x26
  hwl::Metric *v213;                                                   // x22
  __int64 v214;                                                        // x28
  hwl::MetricsMonitor *v215;                                           // x21
  _anonymous_namespace_::GlobalBufferDataReadRequestBW *v216;          // x20
  hwl::MetricsMonitor *v217;                                           // x21
  _anonymous_namespace_::GlobalImageDataReadRequestBW *v218;           // x20
  hwl::MetricsMonitor *v219;                                           // x21
  _anonymous_namespace_::GlobalBufferDataReadBW *v220;                 // x20
  hwl::MetricsMonitor *v221;                                           // x21
  _anonymous_namespace_::GlobalImageUncompressedDataReadBW *v222;      // x20
  hwl::MetricsMonitor *v223;                                           // x20
  _anonymous_namespace_::GlobalImageCompressedDataReadBW *v224;        // x0
  hwl::MetricsMonitor *v225;                                           // x2
  hwl::Metric *v226;                                                   // x19
  __int64 v228;                                                        // x2
  double v229;                                                         // d0
  int v230;                  // [xsp+0h] [xbp+0h]
  int v231;                  // [xsp+0h] [xbp+0h]
  int v232;                  // [xsp+0h] [xbp+0h]
  int v233;                  // [xsp+0h] [xbp+0h]
  int v234;                  // [xsp+0h] [xbp+0h]
  int v235;                  // [xsp+8h] [xbp+8h]
  int v236;                  // [xsp+8h] [xbp+8h]
  int v237;                  // [xsp+8h] [xbp+8h]
  int v238;                  // [xsp+8h] [xbp+8h]
  int v239;                  // [xsp+8h] [xbp+8h]
  int v240;                  // [xsp+10h] [xbp+10h]
  int v241;                  // [xsp+10h] [xbp+10h]
  int v242;                  // [xsp+10h] [xbp+10h]
  int v243;                  // [xsp+10h] [xbp+10h]
  int v244;                  // [xsp+10h] [xbp+10h]
  int v245;                  // [xsp+18h] [xbp+18h]
  int v246;                  // [xsp+18h] [xbp+18h]
  int v247;                  // [xsp+18h] [xbp+18h]
  int v248;                  // [xsp+18h] [xbp+18h]
  int v249;                  // [xsp+18h] [xbp+18h]
  int v250;                  // [xsp+20h] [xbp+20h]
  int v251;                  // [xsp+20h] [xbp+20h]
  int v252;                  // [xsp+20h] [xbp+20h]
  int v253;                  // [xsp+20h] [xbp+20h]
  int v254;                  // [xsp+20h] [xbp+20h]
  int v255;                  // [xsp+28h] [xbp+28h]
  int v256;                  // [xsp+28h] [xbp+28h]
  int v257;                  // [xsp+28h] [xbp+28h]
  int v258;                  // [xsp+28h] [xbp+28h]
  int v259;                  // [xsp+28h] [xbp+28h]
  int v260;                  // [xsp+30h] [xbp+30h]
  void *v261;                // [xsp+30h] [xbp+30h]
  int v262;                  // [xsp+30h] [xbp+30h]
  int v263;                  // [xsp+30h] [xbp+30h]
  void *v264;                // [xsp+30h] [xbp+30h]
  int v265;                  // [xsp+38h] [xbp+38h]
  int v266;                  // [xsp+38h] [xbp+38h]
  int v267;                  // [xsp+38h] [xbp+38h]
  void *v268;                // [xsp+40h] [xbp+40h]
  void *v269;                // [xsp+40h] [xbp+40h]
  void *v270;                // [xsp+40h] [xbp+40h]
  int v271;                  // [xsp+48h] [xbp+48h]
  int v272;                  // [xsp+48h] [xbp+48h]
  int v273;                  // [xsp+48h] [xbp+48h]
  int v274;                  // [xsp+50h] [xbp+50h]
  int v275;                  // [xsp+50h] [xbp+50h]
  int v276;                  // [xsp+50h] [xbp+50h]
  int v277;                  // [xsp+58h] [xbp+58h]
  int v278;                  // [xsp+58h] [xbp+58h]
  int v279;                  // [xsp+58h] [xbp+58h]
  void *v280;                // [xsp+60h] [xbp+60h]
  void *v281;                // [xsp+60h] [xbp+60h]
  void *v282;                // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v283; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v284; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v285; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v286; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v287; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v288; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v289; // [xsp+68h] [xbp+68h]
  int v290;                  // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v291; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v292; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v293; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v294; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v295; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v296; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v297; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v298; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v299; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v300; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v301; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v302; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v303; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v304; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v305; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v306; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v307; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v308; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v309; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v310; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v311; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v312; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v313; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v314; // [xsp+68h] [xbp+68h]
  hwl::MetricsMonitor *v315; // [xsp+68h] [xbp+68h]
  __int64 v316;              // [xsp+70h] [xbp+70h]
  __int64 v317;              // [xsp+70h] [xbp+70h]
  __int64 v318;              // [xsp+70h] [xbp+70h]
  __int64 v319;              // [xsp+70h] [xbp+70h]
  void *v320[2];             // [xsp+80h] [xbp+80h] BYREF
  _BYTE v321[16];            // [xsp+90h] [xbp+90h] BYREF

  v1 = *((_DWORD *)this + 4);
  v3 = **((_QWORD **)this + 1);
  g_DEVICE_ID = v1;
  g_maxClockFreq =
      (*(double(__fastcall **)(__int64))(*(_QWORD *)v3 + 96LL))(v3);
  if (*(double *)&g_maxClockFreq <= 0.0) {
    if ((unsigned int)(g_DEVICE_ID - 1) > 0x1C) {
      v229 = 0.0;
      v228 = 0LL;
    } else {
      v228 = CSWTCH_259[g_DEVICE_ID - 1];
      v229 = (double)(int)v228;
    }
    g_maxClockFreq = *(_QWORD *)&v229;
    g_maxClockFreqIsDefault = 1;
    util::Logger::WriteFormatted(
        2LL,
        "Failed to query the max GPU frequency. Falling back to the default "
        "value for this GPU (%u Hz).",
        v228);
  }
  v4 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v5 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v5, 0, *((hwl::MetricsMonitor **)this + 1), "GPU General",
                    "Basic GPU metrics.");
  hwl::MetricsMonitor::addProfileMetric(v4, v5);
  v6 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v7 = (hwl::Metric *)operator new(0x130uLL);
  `anonymous namespace'::ClocksPerSecond::ClocksPerSecond(
    (int)v7,
    *((_QWORD *)this + 1),
    v8,
    v9,
    v10,
    v11,
    v12,
    v13,
    v230,
    v235,
    v240,
    v245,
    v250,
    v255,
    v260,
    v265,
    v268,
    v271,
    v274,
    v277,
    v280);
  hwl::MetricsMonitor::addProfileMetric(v6, v7);
  v14 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v15 = (hwl::Metric *)operator new(0x130uLL);
  v16 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_BUSY");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v15,
    2LL,
    v16,
    "% Busy",
    "Percentage utilization of the GPU at the current clock rate.\n"
    "This metric can provide you with a sense of how much time the GPU could be performing more work but is not. For a ty"
    "pical game / fullscreen application scenario you would want this value to be 100%.",
    v320,
    4LL,
    4294967273LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v15 = off_ED250;
  hwl::Metric::countableRequired(v15, "RBBM", 6LL, 0LL);
  hwl::Metric::countableRequired(v15, "CP", 0LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v14, v15);
  v17 = "Percentage utilization of the GPU based on the maximum clock rate.\n"
        "Note the actual maximum clock rate for this GPU could not be queried, "
        "so a default value for the GPU will be use"
        "d. This may result in slightly inaccurate metric values.";
  v18 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v19 = (hwl::Metric *)operator new(0x130uLL);
  if (!g_maxClockFreqIsDefault)
    v17 = "Percentage utilization of the GPU based on the maximum clock rate.";
  v20 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "GPU_PERCENT_UTILIZATION");
  `anonymous
      namespace'::A6xMetric::A6xMetric(v19, 3LL, v20, "GPU % Utilization", v17, v320, 4LL, 4294967291LL); if (
          v320[0] != v321) operator delete(v320[0]);
  *(_QWORD *)v19 = off_ED288;
  hwl::Metric::countableRequired(v19, "RBBM", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v18, v19);
  v21 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v22 = (hwl::Metric *)operator new(0x130uLL);
  v23 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_CP_OVERHEAD");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v22,
    4LL,
    v23,
    "% CP Overhead",
    "Percentage of time that CP is busy and the GPU is idle.",
    v320,
    4LL,
    4294967291LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v22 = off_ED2C0;
  hwl::Metric::countableRequired(v22, "CP", 0LL, 0LL);
  hwl::Metric::countableRequired(v22, "CP", 1LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v21, v22);
  v24 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v25 = (hwl::Metric *)operator new(0x130uLL);
  `anonymous namespace'::PercentGpuBusBusy::PercentGpuBusBusy(
    v25,
    *((_QWORD *)this + 1),
    v26,
    v27,
    v28,
    v29,
    v30,
    v31,
    v231,
    v236,
    v241,
    v246,
    v251,
    v256,
    v261);
  hwl::MetricsMonitor::addProfileMetric(v24, v25);
  v32 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v33 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v33, 6, *((hwl::MetricsMonitor **)this + 1), "GPU Stalls",
                    "GPU metrics that measure stalls within the pipeline.");
  hwl::MetricsMonitor::addProfileMetric(v32, v33);
  v34 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v35 = (hwl::Metric *)operator new(0x130uLL);
  v36 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_VERTEX_FETCH_STALL");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v35,
    7LL,
    v36,
    "% Vertex Fetch Stall",
    "Percentage of clock cycles where the GPU cannot make any more requests for vertex data.\n"
    "A high value for this metric implies the GPU cannot get vertex data from memory fast enough, and rendering performan"
    "ce may be negatively affected.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v35 = off_ED2F8;
  hwl::Metric::countableRequired(v35, "PC", 2LL, 0LL);
  hwl::Metric::countableRequired(v35, "RBBM", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v34, v35);
  v37 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v38 = (hwl::Metric *)operator new(0x130uLL);
  v39 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_TEXTURE_FETCH_STALL");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v38,
    8LL,
    v39,
    "% Texture Fetch Stall",
    "Percentage of clock cycles where the shader processors cannot make any more requests for texture data.\n"
    "A high value for this metric implies the shaders cannot get texture data from the texture pipe (L1, L2 cache or memo"
    "ry) fast enough, and rendering performance may be negatively affected.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v38 = off_ED330;
  hwl::Metric::countableRequired(v38, "SP", 4LL, 0LL);
  hwl::Metric::countableRequired(v38, "RBBM", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v37, v38);
  v40 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v41 = (hwl::Metric *)operator new(0x130uLL);
  v42 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "L1_TEXTURE_CACHE_MISS_PER_PIXEL");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v41,
    9LL,
    v42,
    "L1 Texture Cache Miss Per Pixel",
    "Average number of Texture L1 cache misses per pixel.\n"
    "Lower values for this metric imply better memory coherency. If this value is high, consider using compressed texture"
    "s, reducing texture usage, etc.",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v41 = off_ED368;
  hwl::Metric::countableRequired(v41, "TP", 7LL, 0LL);
  `anonymous
      namespace'::A6xMetric::selectCountable(v41, 5LL); hwl:: MetricsMonitor:: addProfileMetric(
          v40, v41);
  v43 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v44 = (hwl::Metric *)operator new(0x130uLL);
  v45 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_TEXTURE_L1_MISS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v44,
    10LL,
    v45,
    "% Texture L1 Miss",
    "Number of L1 texture cache misses divided by L1 texture cache requests.\n"
    "This metric does not consider how many texture requests are made per time period (like the '% GPU L1 Texture cache m"
    "iss' metric), but is simple miss to request ratio.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v44 = off_ED3A0;
  hwl::Metric::countableRequired(v44, "TP", 7LL, 0LL);
  hwl::Metric::countableRequired(v44, "TP", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v43, v44);
  v46 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v47 = (hwl::Metric *)operator new(0x130uLL);
  v48 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_TEXTURE_L2_MISS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v47,
    11LL,
    v48,
    "% Texture L2 Miss",
    "Number of L2 texture cache misses divided by L2 texture cache requests.\n"
    "This metric does not consider how many texture requests are made per time period, but is simple miss to request ratio.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v47 = off_ED3D8;
  hwl::Metric::countableRequired(v47, "UCHE", 4LL, 0LL);
  hwl::Metric::countableRequired(v47, "UCHE", 9LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v46, v47);
  v283 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v49 = (hwl::Metric *)operator new(0x130uLL);
  v50 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_STALLED_ON_SYSTEM_MEMORY");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v49,
    12LL,
    v50,
    "% Stalled on System Memory",
    (const wchar_t *)"Percentage of cycles the L2 cache is stalled waiting for data from system memory.");
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v49 = off_ED410;
  hwl::Metric::countableRequired(v49, "UCHE", 1LL, 0LL);
  hwl::Metric::countableRequired(v49, "RBBM", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v283, v49);
  v284 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v51 = (hwl::Metric *)operator new(0x130uLL);
  v52 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_ICACHE_MISS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v51,
    13LL,
    v52,
    "% Instruction Cache Miss",
    "Number of L1 instruction cache misses divided by L1 instruction cache requests.");
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v51 = off_ED448;
  hwl::Metric::countableRequired(v51, "SP", 51LL, 0LL);
  hwl::Metric::countableRequired(v51, "SP", 52LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v284, v51);
  v53 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v54 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v54, 14, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Primitive Processing",
                    "Metrics relating to primitive counts, rejection, etc.");
  hwl::MetricsMonitor::addProfileMetric(v53, v54);
  v55 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v56 = (hwl::Metric *)operator new(0x130uLL);
  `anonymous namespace'::PreclippedPolygonsPerSecond::PreclippedPolygonsPerSecond(
    (int)v56,
    *((_QWORD *)this + 1),
    v57,
    v58,
    v59,
    v60,
    v61,
    v62,
    v232,
    v237,
    v242,
    v247,
    v252,
    v257,
    v262,
    v266,
    v269,
    v272,
    v275,
    v278,
    v281);
  hwl::MetricsMonitor::addProfileMetric(v55, v56);
  v285 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v63 = (hwl::Metric *)operator new(0x130uLL);
  v64 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_PRIMS_TRIVIALLY_REJECTED");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v63,
    16LL,
    v64,
    "% Prims Trivially Rejected",
    "Percentage of primitives that are trivially rejected.\n"
    "A primitive can be trivially rejected if it is outside the visible region of the render surface.  These primitives a"
    "re ignored by the rasterizer.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v63 = off_ED480;
  hwl::Metric::countableRequired(v63, "TSE", 8LL, 0LL);
  hwl::Metric::countableRequired(v63, "TSE", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v285, v63);
  v286 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v65 = (hwl::Metric *)operator new(0x130uLL);
  v316 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_PRIMS_CLIPPED");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v65,
    17LL,
    v316,
    "% Prims Clipped",
    "Percentage of primitives clipped by the GPU (where new primitives are generated).\n"
    "For a primitive to be clipped, it has to have a visible portion inside the viewport but extend outside the 'guardban"
    "d' - an area that surrounds the viewport and significantly reduces the number of primitives the hardware has to clip.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v65 = off_ED4B8;
  hwl::Metric::countableRequired(v65, "TSE", 9LL, 0LL);
  hwl::Metric::countableRequired(v65, "TSE", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v286, v65);
  v287 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v66 = (hwl::Metric *)operator new(0x130uLL);
  v317 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "AVERAGE_VERTICES_PER_POLYGON");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v66,
    18LL,
    v317,
    "Average Vertices / Polygon",
    "Average number of vertices per polygon.\nThis will be around 3 for triangles, and close to 1 for triangle strips.",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v66 = off_ED4F0;
  hwl::Metric::countableRequired(v66, "PC", 26LL, 0LL);
  hwl::Metric::countableRequired(v66, "TSE", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v287, v66);
  v288 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v67 = (hwl::Metric *)operator new(0x130uLL);
  `anonymous namespace'::ReusedVerticesPerSecond::ReusedVerticesPerSecond(
    (int)v67,
    *((_QWORD *)this + 1),
    v68,
    v69,
    v70,
    v71,
    v72,
    v73,
    v233,
    v238,
    v243,
    v248,
    v253,
    v258,
    v263,
    v267,
    v270,
    v273,
    v276,
    v279,
    v282);
  hwl::MetricsMonitor::addProfileMetric(v288, v67);
  v289 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v74 = (hwl::Metric *)operator new(0x130uLL);
  v318 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "AVERAGE_POLYGON_AREA");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v74,
    20LL,
    v318,
    "Average Polygon Area",
    "Average number of pixels per polygon.\n"
    "Adreno's binning architecture will count a primitive for each 'bin' it covers, so this metric may not exactly match expectations.",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v74 = off_ED528;
  hwl::Metric::countableRequired(v74, "TSE", 14LL, 0LL);
  `anonymous
      namespace'::A6xMetric::selectCountable(v74, 5LL); hwl:: MetricsMonitor:: addProfileMetric(
          v289, v74);
  v75 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v76 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v76, 21, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Shader Processing",
                    "Metrics related to GPU shader processing.");
  hwl::MetricsMonitor::addProfileMetric(v75, v76);
  if ((unsigned int)(g_DEVICE_ID - 24) > 5) {
    v86 = 22;
    v290 = 23;
  } else {
    v77 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v78 = (hwl::Metric *)operator new(0x130uLL);
    `anonymous namespace'::PercentWaveContextOccupancy::PercentWaveContextOccupancy(
      (int)v78,
      *((_QWORD *)this + 1),
      v79,
      v80,
      v81,
      v82,
      v83,
      v84,
      v234,
      v239,
      v244,
      v249,
      v254,
      v259,
      v264);
    v85 = v78;
    v86 = 23;
    v290 = 24;
    hwl::MetricsMonitor::addProfileMetric(v77, v85);
  }
  v87 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v88 = (_anonymous_namespace_::PercentShadersBusy *)operator new(0x130uLL);
  `anonymous
      namespace'::PercentShadersBusy::PercentShadersBusy(v88, v86, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v87, v88);
  v89 = v290;
  v291 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v319 = v89;
  v90 = (hwl::Metric *)operator new(0x130uLL);
  v91 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_SHADERS_STALLED");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v90,
    v319,
    v91,
    "% Shaders Stalled",
    (const wchar_t *)"Percentage of time that all shader cores are idle with at least one active wave.");
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v90 = off_ED560;
  hwl::Metric::countableRequired(v90, "SP", 7LL, 0LL);
  hwl::Metric::countableRequired(v90, "RBBM", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v291, v90);
  v92 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v93 =
      (_anonymous_namespace_::VerticesShadedPerSecond *)operator new(0x130uLL);
  `anonymous namespace'::VerticesShadedPerSecond::VerticesShadedPerSecond(
    v93,
    v86 + 2,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v92, v93);
  v94 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v95 =
      (_anonymous_namespace_::FragmentsShadedPerSecond *)operator new(0x130uLL);
  `anonymous namespace'::FragmentsShadedPerSecond::FragmentsShadedPerSecond(
    v95,
    v86 + 3,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v94, v95);
  v96 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v97 = (_anonymous_namespace_::VertexInstructionsPerSecond *)operator new(
      0x130uLL);
  `anonymous namespace'::VertexInstructionsPerSecond::VertexInstructionsPerSecond(
    v97,
    v86 + 4,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v96, v97);
  v98 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v99 = (_anonymous_namespace_::FragmentInstructionsPerSecond *)operator new(
      0x130uLL);
  `anonymous namespace'::FragmentInstructionsPerSecond::FragmentInstructionsPerSecond(
    v99,
    v86 + 5,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v98, v99);
  v100 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v101 =
      (_anonymous_namespace_::FragmentALUInstructionsPerSec_Full *)operator new(
          0x130uLL);
  `anonymous namespace'::FragmentALUInstructionsPerSec_Full::FragmentALUInstructionsPerSec_Full(
    v101,
    v86 + 6,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v100, v101);
  v102 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v103 =
      (_anonymous_namespace_::FragmentALUInstructionsPerSec_Half *)operator new(
          0x130uLL);
  `anonymous namespace'::FragmentALUInstructionsPerSec_Half::FragmentALUInstructionsPerSec_Half(
    v103,
    v86 + 7,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v102, v103);
  v104 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v105 = (_anonymous_namespace_::FragmentInterpolationInstructionsPerSecond *)
      operator new(0x130uLL);
  `anonymous namespace'::FragmentInterpolationInstructionsPerSecond::FragmentInterpolationInstructionsPerSecond(
    v105,
    v86 + 8,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v104, v105);
  v106 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v107 =
      (_anonymous_namespace_::FragmentEFUInstructionsPerSecond *)operator new(
          0x130uLL);
  `anonymous namespace'::FragmentEFUInstructionsPerSecond::FragmentEFUInstructionsPerSecond(
    v107,
    v86 + 9,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v106, v107);
  v292 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v108 = (hwl::Metric *)operator new(0x130uLL);
  v109 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "TEXTURES_PER_VERTEX");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v108,
    v86 + 10,
    v109,
    "Textures / Vertex",
    "Average number of textures referenced per vertex.",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v108 = off_ED598;
  hwl::Metric::countableRequired(v108, "PC", 26LL, 0LL);
  hwl::Metric::countableRequired(v108, "SP", 33LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v292, v108);
  v110 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v111 = (_anonymous_namespace_::TexturesPerFragment *)operator new(0x130uLL);
  `anonymous
      namespace'::TexturesPerFragment::TexturesPerFragment(v111, v86 + 11, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v110, v111);
  v112 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v113 = (_anonymous_namespace_::ALUPerVertex *)operator new(0x130uLL);
  `anonymous
      namespace'::ALUPerVertex::ALUPerVertex(v113, v86 + 12, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v112, v113);
  v114 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v115 = (_anonymous_namespace_::ALUPerFragment *)operator new(0x130uLL);
  `anonymous
      namespace'::ALUPerFragment::ALUPerFragment(v115, v86 + 13, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v114, v115);
  v293 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v116 = (hwl::Metric *)operator new(0x130uLL);
  v117 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "EFU_PER_FRAGMENT");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v116,
    v86 + 14,
    v117,
    "EFU / Fragment",
    "Average number of scalar fragment shader EFU instructions issued per shaded fragment.\n"
    "Does not include Vertex EFU instructions",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v116 = off_ED5D0;
  hwl::Metric::countableRequired(v116, "SP", 39LL, 0LL);
  `anonymous
      namespace'::A6xMetric::selectCountable(v116, 0LL); hwl:: MetricsMonitor:: addProfileMetric(
          v293, v116);
  v294 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v118 = (hwl::Metric *)operator new(0x130uLL);
  v119 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "EFU_PER_VERTEX");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v118,
    v86 + 15,
    v119,
    "EFU / Vertex",
    "Average number of scalar vertex shader EFU instructions issued per shaded vertex.\n"
    "Does not include fragment EFU instructions",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v118 = off_ED608;
  hwl::Metric::countableRequired(v118, "PC", 26LL, 0LL);
  hwl::Metric::countableRequired(v118, "SP", 34LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v294, v118);
  v295 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v120 = (hwl::Metric *)operator new(0x130uLL);
  v121 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320,
                            "INTERPOLATION_INSTRUCTIONS_PER_FRAGMENT");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v120,
    v86 + 16,
    v121,
    "Interpolation Instructions / Fragment",
    "Average number of barycentric interpolation scalar instructions issued per shaded fragment.",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v120 = off_ED640;
  hwl::Metric::countableRequired(v120, "SP", 42LL, 0LL);
  `anonymous
      namespace'::A6xMetric::selectCountable(v120, 0LL); hwl:: MetricsMonitor:: addProfileMetric(
          v295, v120);
  v122 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v123 = (_anonymous_namespace_::PercentTimeShadingFragments *)operator new(
      0x130uLL);
  `anonymous namespace'::PercentTimeShadingFragments::PercentTimeShadingFragments(
    v123,
    v86 + 17,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v122, v123);
  v124 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v125 = (_anonymous_namespace_::PercentTimeShadingVertices *)operator new(
      0x130uLL);
  `anonymous namespace'::PercentTimeShadingVertices::PercentTimeShadingVertices(
    v125,
    v86 + 18,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v124, v125);
  v126 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v127 = (_anonymous_namespace_::PercentTimeCompute *)operator new(0x130uLL);
  `anonymous
      namespace'::PercentTimeCompute::PercentTimeCompute(v127, v86 + 19, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v126, v127);
  v128 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v129 =
      (_anonymous_namespace_::PercentShaderALUCapacityUtilized *)operator new(
          0x130uLL);
  `anonymous namespace'::PercentShaderALUCapacityUtilized::PercentShaderALUCapacityUtilized(
    v129,
    v86 + 20,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v128, v129);
  v130 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v131 =
      (_anonymous_namespace_::PercentKernelALUCapacityUtilized *)operator new(
          0x130uLL);
  `anonymous namespace'::PercentKernelALUCapacityUtilized::PercentKernelALUCapacityUtilized(
    v131,
    v86 + 21,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v130, v131);
  v296 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v132 = (hwl::Metric *)operator new(0x130uLL);
  v133 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_TIME_ALUS_WORKING");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v132,
    v86 + 22,
    v133,
    "% Time ALUs Working",
    "Percentage of time the ALUs are working while the Shaders are busy.",
    v320,
    4LL,
    0xFFFFFFFFLL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v132 = off_ED678;
  hwl::Metric::countableRequired(v132, "SP", 0LL, 0LL);
  hwl::Metric::countableRequired(v132, "SP", 1LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v296, v132);
  v297 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v134 = (hwl::Metric *)operator new(0x130uLL);
  v135 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_TIME_EFUS_WORKING");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v134,
    v86 + 23,
    v135,
    "% Time EFUs Working",
    "Percentage of time the EFUs are working while the Shaders are busy.",
    v320,
    4LL,
    0xFFFFFFFFLL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v134 = off_ED6B0;
  hwl::Metric::countableRequired(v134, "SP", 0LL, 0LL);
  hwl::Metric::countableRequired(v134, "SP", 2LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v297, v134);
  v298 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v136 = (hwl::Metric *)operator new(0x130uLL);
  v137 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_NEAREST_FILTERED");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v136,
    v86 + 24,
    v137,
    "% Nearest Filtered",
    "Percent of texels filtered using the 'Nearest' sampling method.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v136 = off_ED6E8;
  hwl::Metric::countableRequired(v136, "TP", 25LL, 0LL);
  hwl::Metric::countableRequired(v136, "TP", 10LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v298, v136);
  v299 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v138 = (hwl::Metric *)operator new(0x130uLL);
  v139 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_LINEAR_FILTERED");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v138,
    v86 + 25,
    v139,
    "% Linear Filtered",
    "Percent of texels filtered using the 'Linear' sampling method.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v138 = off_ED720;
  hwl::Metric::countableRequired(v138, "TP", 10LL, 0LL);
  hwl::Metric::countableRequired(v138, "TP", 26LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v299, v138);
  v300 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v140 = (hwl::Metric *)operator new(0x130uLL);
  v141 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_ANISOTROPIC_FILTERED");
  `anonymous
      namespace'::A6xMetric::A6xMetric(v140, v86 + 26, v141, "% Anisotropic Filtered", v142); if (
          v320[0] != v321) operator delete(v320[0]);
  *(_QWORD *)v140 = off_ED758;
  hwl::Metric::countableRequired(v140, "TP", 10LL, 0LL);
  hwl::Metric::countableRequired(v140, "TP", 28LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v300, v140);
  v301 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v143 = (hwl::Metric *)operator new(0x130uLL);
  v144 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_NON_BASE_LEVEL_TEXTURES");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v143,
    v86 + 27,
    v144,
    "% Non-Base Level Textures",
    "Percent of texels coming from a non-base MIP level.",
    v320,
    4LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v143 = off_ED790;
  hwl::Metric::countableRequired(v143, "TP", 10LL, 0LL);
  hwl::Metric::countableRequired(v143, "TP", 29LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v301, v143);
  v302 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v145 = (hwl::Metric *)operator new(0x130uLL);
  v146 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_TEXTURE_PIPES_BUSY");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v145,
    v86 + 28,
    v146,
    "% Texture Pipes Busy",
    "Percentage of time that any texture pipe is busy.",
    v320,
    4LL,
    0xFFFFFFFFLL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v145 = off_ED7C8;
  hwl::Metric::countableRequired(v145, "TP", 0LL, 0LL);
  hwl::Metric::countableRequired(v145, "RBBM", 6LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v302, v145);
  v147 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v148 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v148, v86 + 29, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Memory Stats", "GPU memory access related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v147, v148);
  v149 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v150 = (_anonymous_namespace_::ReadTotalBW *)operator new(0x130uLL);
  `anonymous
      namespace'::ReadTotalBW::ReadTotalBW(v150, v86 + 30, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v149, v150);
  v151 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v152 = (_anonymous_namespace_::WriteTotalBW *)operator new(0x130uLL);
  `anonymous
      namespace'::WriteTotalBW::WriteTotalBW(v152, v86 + 31, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v151, v152);
  v153 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v154 =
      (_anonymous_namespace_::TextureMemoryReadBW_BytesPerSecond *)operator new(
          0x130uLL);
  `anonymous namespace'::TextureMemoryReadBW_BytesPerSecond::TextureMemoryReadBW_BytesPerSecond(
    v154,
    v86 + 32,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v153, v154);
  v155 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v156 = (_anonymous_namespace_::UBWCTextureMemoryReadBW_BytesPerSecond *)
      operator new(0x130uLL);
  `anonymous namespace'::UBWCTextureMemoryReadBW_BytesPerSecond::UBWCTextureMemoryReadBW_BytesPerSecond(
    v156,
    v86 + 33,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v155, v156);
  v157 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v158 = (_anonymous_namespace_::VertexMemoryRead_BytesPerSecond *)operator new(
      0x130uLL);
  `anonymous namespace'::VertexMemoryRead_BytesPerSecond::VertexMemoryRead_BytesPerSecond(
    v158,
    v86 + 34,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v157, v158);
  v159 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v160 = (_anonymous_namespace_::SPMemoryRead_BytesPerSecond *)operator new(
      0x130uLL);
  `anonymous namespace'::SPMemoryRead_BytesPerSecond::SPMemoryRead_BytesPerSecond(
    v160,
    v86 + 35,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v159, v160);
  v303 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v161 = (hwl::Metric *)operator new(0x130uLL);
  v162 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "AVG_BYTES_PER_FRAGMENT");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v161,
    v86 + 36,
    v162,
    "Avg Bytes / Fragment",
    "Average number of bytes transferred from main memory for each fragment.",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v161 = off_ED800;
  hwl::Metric::countableRequired(v161, "UCHE", 4LL, 0LL);
  `anonymous
      namespace'::A6xMetric::selectCountable(v161, 5LL); hwl:: MetricsMonitor:: addProfileMetric(
          v303, v161);
  v304 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v163 = (hwl::Metric *)operator new(0x130uLL);
  v164 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "AVG_BYTES_PER_VERTEX");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v163,
    v86 + 37,
    v164,
    "Avg Bytes / Vertex",
    "Average number of bytes transferred from main memory for each vertex.",
    v320,
    2LL,
    4294967279LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v163 = off_ED838;
  hwl::Metric::countableRequired(v163, "UCHE", 5LL, 0LL);
  hwl::Metric::countableRequired(v163, "PC", 26LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v304, v163);
  v165 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v166 = (_anonymous_namespace_::VisStreamWrites_BytesPersec *)operator new(
      0x130uLL);
  `anonymous namespace'::VisStreamWrites_BytesPersec::VisStreamWrites_BytesPersec(
    v166,
    v86 + 38,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v165, v166);
  v167 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v168 =
      (_anonymous_namespace_::AvgMemoryLatencyCycles *)operator new(0x130uLL);
  `anonymous namespace'::AvgMemoryLatencyCycles::AvgMemoryLatencyCycles(
    v168,
    v86 + 39,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v167, v168);
  v169 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v170 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v170, v86 + 40, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Preemption", "GPU preemption related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v169, v170);
  v171 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v172 = (_anonymous_namespace_::PreemptionsPerSecond *)operator new(0x130uLL);
  `anonymous
      namespace'::PreemptionsPerSecond::PreemptionsPerSecond(v172, v86 + 41, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v171, v172);
  v173 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v174 = (_anonymous_namespace_::AvgPreemptionDelay *)operator new(0x130uLL);
  `anonymous
      namespace'::AvgPreemptionDelay::AvgPreemptionDelay(v174, v86 + 42, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor:: addProfileMetric(
          v173, v174);
  v175 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v176 = (_anonymous_namespace_::AvgPreemptionSaveTime *)operator new(0x130uLL);
  `anonymous namespace'::AvgPreemptionSaveTime::AvgPreemptionSaveTime(
    v176,
    v86 + 43,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v175, v176);
  v177 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v178 =
      (_anonymous_namespace_::AvgPreemptionRestoreTime *)operator new(0x130uLL);
  `anonymous namespace'::AvgPreemptionRestoreTime::AvgPreemptionRestoreTime(
    v178,
    v86 + 44,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v177, v178);
  v179 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v180 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v180, v86 + 45, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Compute", "GPU compute related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v179, v180);
  v181 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v182 = (_anonymous_namespace_::PercentComputeKernelLoadCycles *)operator new(
      0x130uLL);
  `anonymous namespace'::PercentComputeKernelLoadCycles::PercentComputeKernelLoadCycles(
    v182,
    v86 + 46,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v181, v182);
  v305 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v183 = (hwl::Metric *)operator new(0x130uLL);
  v184 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_GLOBAL_BUFFER_READ_L2_HIT");
  `anonymous
      namespace'::A6xMetric::A6xMetric(v183, v86 + 47, v184, "% Global Buffer Read L2 Hit", v185); if (
          v320[0] != v321) operator delete(v320[0]);
  *(_QWORD *)v183 = off_ED870;
  hwl::Metric::countableRequired(v183, "UCHE", 8LL, 0LL);
  hwl::Metric::countableRequired(v183, "UCHE", 13LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v305, v183);
  v306 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v186 = (hwl::Metric *)operator new(0x130uLL);
  v187 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_GLOBAL_BUFFER_WRITE_L2_HIT");
  `anonymous
% Global Buffer Write L2 Hit      namespace'::A6xMetric::A6xMetric(v186, v86 + 48, v187, "", v188); if (
          v320[0] != v321) operator delete(v320[0]);
  *(_QWORD *)v186 = off_ED8A8;
  hwl::Metric::countableRequired(v186, "UCHE", 18LL, 0LL);
  hwl::Metric::countableRequired(v186, "UCHE", 15LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v306, v186);
  v307 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v189 = (hwl::Metric *)operator new(0x130uLL);
  v190 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_IMAGE_READ_L2_HIT");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v189,
    v86 + 49,
    v190,
    "% Image Read L2 Hit",
    "Percentage of total image read requests that were fulfilled by L2 cache hit which is populated by looking at the num"
    "ber of read requests that were forwarded to VBIF to read from the system memory.",
    v320,
    4LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v189 = off_ED8E0;
  hwl::Metric::countableRequired(v189, "UCHE", 4LL, 0LL);
  hwl::Metric::countableRequired(v189, "UCHE", 9LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v307, v189);
  v308 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v191 = (hwl::Metric *)operator new(0x130uLL);
  v192 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "LOCAL_MEMORY_ATOMIC_INSTRUCTIONS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v191,
    v86 + 50,
    v192,
    "Local Memory Atomic Instructions",
    "Number of Local Memory Atomic Instructions executed by SP during a given sample period.",
    v320,
    2LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v191 = off_ED918;
  hwl::Metric::countableRequired(v191, "SP", 29LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v308, v191);
  v309 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v193 = (hwl::Metric *)operator new(0x130uLL);
  v194 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "GLOBAL_MEMORY_ATOMIC_INSTRUCTIONS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v193,
    v86 + 51,
    v194,
    "Global Memory Atomic Instructions",
    "Number of Global Memory Atomic Instructions executed by SP during a given sample period.",
    v320,
    2LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v193 = off_ED950;
  hwl::Metric::countableRequired(v193, "SP", 32LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v309, v193);
  v310 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v195 = (hwl::Metric *)operator new(0x130uLL);
  v196 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "LOCAL_MEMORY_LOAD_INSTRUCTIONS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v195,
    v86 + 52,
    v196,
    "Local Memory Load Instructions",
    "Number of Local Memory Load Instructions executed by SP during a given sample period.",
    v320,
    2LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v195 = off_ED988;
  hwl::Metric::countableRequired(v195, "SP", 27LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v310, v195);
  v311 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v197 = (hwl::Metric *)operator new(0x130uLL);
  v198 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "NUM_GLOBAL_MEMORY_LOAD_INSTRUCTIONS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v197,
    v86 + 53,
    v198,
    "Global Memory Load Instructions",
    "Number of Global Memory Load Instructions executed by SP during a given sample period.",
    v320,
    2LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v197 = off_ED9C0;
  hwl::Metric::countableRequired(v197, "SP", 30LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v311, v197);
  v312 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v199 = (hwl::Metric *)operator new(0x130uLL);
  v200 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "LOCAL_MEMORY_STORE_INSTRUCTIONS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v199,
    v86 + 54,
    v200,
    "Local Memory Store Instructions",
    "Number of Local Memory Store Instructions executed by SP during a given sample period.",
    v320,
    2LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v199 = off_ED9F8;
  hwl::Metric::countableRequired(v199, "SP", 28LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v312, v199);
  v313 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v201 = (hwl::Metric *)operator new(0x130uLL);
  v202 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "GLOBAL_MEMORY_STORE_INSTRUCTIONS");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v201,
    v86 + 55,
    v202,
    "Global Memory Store Instructions",
    "Number of Global Memory Store Instructions executed by SP during a given sample period.",
    v320,
    2LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v201 = off_EDA30;
  hwl::Metric::countableRequired(v201, "SP", 31LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v313, v201);
  v203 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v204 =
      (_anonymous_namespace_::AvgLoadStoreInstructionsPerCycle *)operator new(
          0x130uLL);
  `anonymous namespace'::AvgLoadStoreInstructionsPerCycle::AvgLoadStoreInstructionsPerCycle(
    v204,
    v86 + 56,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v203, v204);
  v314 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v205 = (hwl::Metric *)operator new(0x130uLL);
  v206 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "LOAD_STORE_UTILIZATION");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v205,
    v86 + 57,
    v206,
    "Load-Store Utilization",
    "Percentage of the Load-Store unit is utilized compared to theoretical Load/Store throughput.",
    v320,
    4LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v205 = off_EDA68;
  hwl::Metric::countableRequired(v205, "SP", 63LL, 0LL);
  hwl::Metric::countableRequired(v205, "SP", 0LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v314, v205);
  v315 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v207 = (hwl::Metric *)operator new(0x130uLL);
  v208 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "PERCENT_L1_HIT");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v207,
    v86 + 58,
    v208,
    "% L1 Hit",
    "Percentage of L1 texture cache requests that were hits.",
    v320,
    4LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v207 = off_EDAA0;
  hwl::Metric::countableRequired(v207, "TP", 6LL, 0LL);
  hwl::Metric::countableRequired(v207, "TP", 7LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v315, v207);
  v209 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v210 = (hwl::Metric *)operator new(0x130uLL);
  v211 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "BYTES_DATA_WRITE_REQUESTED");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v210,
    v86 + 59,
    v211,
    "Bytes Data Write Requested",
    "Number of bytes requested to be written by the GPU.",
    v320,
    2LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v210 = off_EDAD8;
  hwl::Metric::countableRequired(v210, "UCHE", 15LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v209, v210);
  v212 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v213 = (hwl::Metric *)operator new(0x130uLL);
  v214 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v320, "BYTES_DATA_ACTUALLY_WRITTEN");
  `anonymous namespace'::A6xMetric::A6xMetric(
    v213,
    v86 + 60,
    v214,
    "Bytes Data Actually Written",
    "Number of bytes requested to be written by the GPU",
    v320,
    2LL,
    19LL);
  if (v320[0] != v321)
    operator delete(v320[0]);
  *(_QWORD *)v213 = off_EDB10;
  hwl::Metric::countableRequired(v213, "UCHE", 18LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v212, v213);
  v215 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v216 = (_anonymous_namespace_::GlobalBufferDataReadRequestBW *)operator new(
      0x130uLL);
  `anonymous namespace'::GlobalBufferDataReadRequestBW::GlobalBufferDataReadRequestBW(
    v216,
    v86 + 61,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v215, v216);
  v217 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v218 = (_anonymous_namespace_::GlobalImageDataReadRequestBW *)operator new(
      0x130uLL);
  `anonymous namespace'::GlobalImageDataReadRequestBW::GlobalImageDataReadRequestBW(
    v218,
    v86 + 62,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v217, v218);
  v219 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v220 =
      (_anonymous_namespace_::GlobalBufferDataReadBW *)operator new(0x130uLL);
  `anonymous namespace'::GlobalBufferDataReadBW::GlobalBufferDataReadBW(
    v220,
    v86 + 63,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v219, v220);
  v221 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v222 =
      (_anonymous_namespace_::GlobalImageUncompressedDataReadBW *)operator new(
          0x130uLL);
  `anonymous namespace'::GlobalImageUncompressedDataReadBW::GlobalImageUncompressedDataReadBW(
    v222,
    v86 + 64,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v221, v222);
  v223 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v224 = (_anonymous_namespace_::GlobalImageCompressedDataReadBW *)operator new(
      0x130uLL);
  v225 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v226 = v224;
  `anonymous
      namespace'::GlobalImageCompressedDataReadBW::GlobalImageCompressedDataReadBW(v224, v86 + 65, v225); hwl:: MetricsMonitor:: addProfileMetric(
          v223, v226);
  return 1LL;
}