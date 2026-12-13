__int64 __fastcall hwl::A7x::defineMetrics(hwl::A7x *this) {
  int v2;                                                                // w1
  _QWORD *v3;                                                            // x0
  hwl::MetricsMonitor *v4;                                               // x21
  hwl::Label *v5;                                                        // x20
  hwl::MetricsMonitor *v6;                                               // x21
  hwl::Metric *v7;                                                       // x20
  int v8;                                                                // w2
  int v9;                                                                // w3
  int v10;                                                               // w4
  int v11;                                                               // w5
  int v12;                                                               // w6
  int v13;                                                               // w7
  hwl::MetricsMonitor *v14;                                              // x23
  A7xMetric *v15;                                                        // x21
  __int64 v16;                                                           // x22
  const char *v17;                                                       // x24
  hwl::MetricsMonitor *v18;                                              // x23
  A7xMetric *v19;                                                        // x21
  __int64 v20;                                                           // x25
  hwl::MetricsMonitor *v21;                                              // x23
  A7xMetric *v22;                                                        // x21
  __int64 v23;                                                           // x24
  hwl::MetricsMonitor *v24;                                              // x23
  A7xMetric *v25;                                                        // x21
  __int64 v26;                                                           // x24
  hwl::MetricsMonitor *v27;                                              // x23
  A7xMetric *v28;                                                        // x21
  __int64 v29;                                                           // x24
  hwl::MetricsMonitor *v30;                                              // x23
  hwl::Label *v31;                                                       // x21
  hwl::MetricsMonitor *v32;                                              // x23
  hwl::Metric *v33;                                                      // x21
  int v34;                                                               // w2
  int v35;                                                               // w3
  int v36;                                                               // w4
  int v37;                                                               // w5
  int v38;                                                               // w6
  int v39;                                                               // w7
  hwl::MetricsMonitor *v40;                                              // x0
  __int64 v41;                                                           // x23
  int v42;                                                               // w27
  hwl::MetricsMonitor *v43;                                              // x28
  A7xMetric *v44;                                                        // x21
  __int64 v45;                                                           // x24
  hwl::MetricsMonitor *v46;                                              // x28
  A7xMetric *v47;                                                        // x21
  __int64 v48;                                                           // x23
  A7xMetric *v49;                                                        // x21
  __int64 v50;                                                           // x24
  hwl::MetricsMonitor *v51;                                              // x28
  _anonymous_namespace_::PercentTextureL1Miss *v52;                      // x21
  A7xMetric *v53;                                                        // x21
  __int64 v54;                                                           // x28
  A7xMetric *v55;                                                        // x21
  __int64 v56;                                                           // x28
  hwl::MetricsMonitor *v57;                                              // x28
  _anonymous_namespace_::PercentICacheMiss *v58;                         // x21
  hwl::MetricsMonitor *v59;                                              // x28
  hwl::Label *v60;                                                       // x21
  hwl::MetricsMonitor *v61;                                              // x28
  _anonymous_namespace_::PreclippedPolygonsPerSecond *v62;               // x21
  A7xMetric *v63;                                                        // x21
  __int64 v64;                                                           // x28
  A7xMetric *v65;                                                        // x21
  A7xMetric *v66;                                                        // x21
  _anonymous_namespace_::ReusedVerticesPerSecond *v67;                   // x21
  A7xMetric *v68;                                                        // x21
  A7xMetric *v69;                                                        // x21
  __int64 v70;                                                           // x28
  A7xMetric *v71;                                                        // x21
  A7xMetric *v72;                                                        // x21
  __int64 v73;                                                           // x28
  hwl::Metric *v74;                                                      // x1
  int v75;                                                               // w21
  hwl::Label *v76;                                                       // x28
  hwl::MetricsMonitor *v77;                                              // x28
  _anonymous_namespace_::PercentRTUBusy *v78;                            // x21
  hwl::MetricsMonitor *v79;                                              // x28
  _anonymous_namespace_::RTURayBoxIntersectionsPerInstruction *v80;      // x21
  hwl::MetricsMonitor *v81;                                              // x28
  _anonymous_namespace_::RTURayTriangleIntersectionsPerInstruction *v82; // x21
  hwl::MetricsMonitor *v83;                                              // x28
  _anonymous_namespace_::AvgBVHFetchLatencyCycles *v84;                  // x27
  A7xMetric *v85;                                                        // x27
  A7xMetric *v86;                                                        // x27
  __int64 v87;                                                           // x28
  hwl::MetricsMonitor *v88;                                              // x28
  _anonymous_namespace_::VerticesShadedPerSecond *v89;                   // x27
  hwl::MetricsMonitor *v90;                                              // x28
  _anonymous_namespace_::FragmentsShadedPerSecond *v91;                  // x27
  hwl::MetricsMonitor *v92;                                              // x28
  _anonymous_namespace_::VertexInstructionsPerSecond *v93;               // x27
  hwl::MetricsMonitor *v94;                                              // x28
  _anonymous_namespace_::FragmentInstructionsPerSecond *v95;             // x27
  hwl::MetricsMonitor *v96;                                              // x28
  _anonymous_namespace_::FragmentALUInstructionsPerSec_Full *v97;        // x27
  hwl::MetricsMonitor *v98;                                              // x28
  _anonymous_namespace_::FragmentALUInstructionsPerSec_Half *v99;        // x27
  hwl::MetricsMonitor *v100;                                             // x28
  _anonymous_namespace_::FragmentInterpolationInstructionsPerSecond
      *v101;                                                           // x27
  hwl::MetricsMonitor *v102;                                           // x28
  _anonymous_namespace_::FragmentEFUInstructionsPerSecond *v103;       // x27
  hwl::MetricsMonitor *v104;                                           // x28
  _anonymous_namespace_::TexturesPerVertex *v105;                      // x27
  A7xMetric *v106;                                                     // x27
  __int64 v107;                                                        // x28
  hwl::MetricsMonitor *v108;                                           // x28
  _anonymous_namespace_::ALUPerVertex *v109;                           // x27
  A7xMetric *v110;                                                     // x27
  __int64 v111;                                                        // x28
  A7xMetric *v112;                                                     // x27
  __int64 v113;                                                        // x28
  A7xMetric *v114;                                                     // x27
  __int64 v115;                                                        // x28
  A7xMetric *v116;                                                     // x27
  __int64 v117;                                                        // x28
  A7xMetric *v118;                                                     // x27
  __int64 v119;                                                        // x28
  A7xMetric *v120;                                                     // x27
  __int64 v121;                                                        // x28
  A7xMetric *v122;                                                     // x27
  __int64 v123;                                                        // x28
  hwl::MetricsMonitor *v124;                                           // x28
  _anonymous_namespace_::PercentShaderALUCapacityUtilized *v125;       // x27
  A7xMetric *v126;                                                     // x27
  __int64 v127;                                                        // x28
  A7xMetric *v128;                                                     // x27
  __int64 v129;                                                        // x28
  A7xMetric *v130;                                                     // x27
  __int64 v131;                                                        // x28
  A7xMetric *v132;                                                     // x27
  __int64 v133;                                                        // x28
  A7xMetric *v134;                                                     // x27
  __int64 v135;                                                        // x28
  A7xMetric *v136;                                                     // x27
  __int64 v137;                                                        // x28
  double v138;                                                         // d0
  A7xMetric *v139;                                                     // x27
  __int64 v140;                                                        // x28
  A7xMetric *v141;                                                     // x27
  __int64 v142;                                                        // x28
  A7xMetric *v143;                                                     // x27
  __int64 v144;                                                        // x28
  hwl::MetricsMonitor *v145;                                           // x28
  hwl::Label *v146;                                                    // x27
  _anonymous_namespace_::ReadTotalBW *v147;                            // x28
  hwl::MetricsMonitor *v148;                                           // x28
  _anonymous_namespace_::WriteTotalBW *v149;                           // x27
  hwl::MetricsMonitor *v150;                                           // x28
  _anonymous_namespace_::TextureMemoryReadBW_BytesPerSecond *v151;     // x27
  hwl::MetricsMonitor *v152;                                           // x28
  _anonymous_namespace_::UBWCTextureMemoryReadBW_BytesPerSecond *v153; // x27
  hwl::MetricsMonitor *v154;                                           // x28
  _anonymous_namespace_::VertexMemoryRead_BytesPerSecond *v155;        // x27
  hwl::MetricsMonitor *v156;                                           // x28
  _anonymous_namespace_::SPMemoryRead_BytesPerSecond *v157;            // x27
  hwl::MetricsMonitor *v158;                                           // x28
  _anonymous_namespace_::AvgBytesPerFragment *v159;                    // x27
  hwl::MetricsMonitor *v160;                                           // x28
  _anonymous_namespace_::AvgBytesPerVertex *v161;                      // x27
  hwl::MetricsMonitor *v162;                                           // x28
  _anonymous_namespace_::VisStreamWrites_BytesPersec *v163;            // x27
  int v164;                                                            // w21
  hwl::MetricsMonitor *v165;                                           // x28
  _anonymous_namespace_::AvgMemoryLatencyCycles *v166;                 // x27
  hwl::MetricsMonitor *v167;                                           // x28
  hwl::Label *v168;                                                    // x27
  hwl::MetricsMonitor *v169;                                           // x28
  _anonymous_namespace_::PreemptionsPerSecond *v170;                   // x27
  hwl::MetricsMonitor *v171;                                           // x28
  _anonymous_namespace_::AvgPreemptionDelay *v172;                     // x27
  hwl::MetricsMonitor *v173;                                           // x28
  _anonymous_namespace_::AvgPreemptionSaveTime *v174;                  // x27
  hwl::MetricsMonitor *v175;                                           // x28
  _anonymous_namespace_::AvgPreemptionRestoreTime *v176;               // x27
  hwl::MetricsMonitor *v177;                                           // x28
  hwl::Label *v178;                                                    // x27
  A7xMetric *v179;                                                     // x27
  __int64 v180;                                                        // x28
  A7xMetric *v181;                                                     // x26
  __int64 v182;                                                        // x28
  double v183;                                                         // d0
  A7xMetric *v184;                                                     // x26
  __int64 v185;                                                        // x28
  double v186;                                                         // d0
  hwl::MetricsMonitor *v187;                                           // x27
  A7xMetric *v188;                                                     // x26
  __int64 v189;                                                        // x28
  A7xMetric *v190;                                                     // x26
  __int64 v191;                                                        // x28
  A7xMetric *v192;                                                     // x26
  __int64 v193;                                                        // x28
  A7xMetric *v194;                                                     // x26
  __int64 v195;                                                        // x28
  A7xMetric *v196;                                                     // x26
  __int64 v197;                                                        // x28
  A7xMetric *v198;                                                     // x26
  __int64 v199;                                                        // x28
  A7xMetric *v200;                                                     // x26
  __int64 v201;                                                        // x28
  hwl::MetricsMonitor *v202;                                           // x26
  _anonymous_namespace_::AvgLoadStoreInstructionsPerCycle *v203;       // x28
  A7xMetric *v204;                                                     // x26
  __int64 v205;                                                        // x28
  hwl::MetricsMonitor *v206;                                           // x27
  A7xMetric *v207;                                                     // x23
  __int64 v208;                                                        // x28
  hwl::MetricsMonitor *v209;                                           // x26
  A7xMetric *v210;                                                     // x23
  __int64 v211;                                                        // x28
  hwl::MetricsMonitor *v212;                                           // x27
  A7xMetric *v213;                                                     // x23
  __int64 v214;                                                        // x28
  hwl::MetricsMonitor *v215;                                           // x22
  _anonymous_namespace_::GlobalBufferDataReadRequestBW *v216;          // x20
  hwl::MetricsMonitor *v217;                                           // x22
  _anonymous_namespace_::GlobalImageDataReadRequestBW *v218;           // x20
  hwl::MetricsMonitor *v219;                                           // x22
  _anonymous_namespace_::GlobalBufferDataReadBW *v220;                 // x20
  hwl::MetricsMonitor *v221;                                           // x22
  _anonymous_namespace_::GlobalImageUncompressedDataReadBW *v222;      // x20
  hwl::MetricsMonitor *v223;                                           // x20
  _anonymous_namespace_::GlobalImageCompressedDataReadBW *v224;        // x0
  hwl::MetricsMonitor *v225;                                           // x2
  hwl::Metric *v226;                                                   // x19
  _anonymous_namespace_::ReadTotalBW *v228;                            // x28
  hwl::MetricsMonitor *v229;                                           // x28
  _anonymous_namespace_::WriteTotalBW *v230;                           // x27
  hwl::MetricsMonitor *v231;                                           // x28
  _anonymous_namespace_::VertexMemoryRead_BytesPerSecond *v232;        // x27
  hwl::MetricsMonitor *v233;                                           // x28
  _anonymous_namespace_::SPMemoryRead_BytesPerSecond *v234;            // x27
  hwl::MetricsMonitor *v235;                                           // x28
  _anonymous_namespace_::AvgBytesPerFragment *v236;                    // x27
  hwl::MetricsMonitor *v237;                                           // x28
  _anonymous_namespace_::AvgBytesPerVertex *v238;                      // x27
  hwl::MetricsMonitor *v239;                                           // x28
  _anonymous_namespace_::VisStreamWrites_BytesPersec *v240;            // x27
  __int64 v241;                                                        // x2
  double v242;                                                         // d0
  int v243;                  // [xsp+0h] [xbp+0h]
  int v244;                  // [xsp+0h] [xbp+0h]
  int v245;                  // [xsp+8h] [xbp+8h]
  int v246;                  // [xsp+8h] [xbp+8h]
  int v247;                  // [xsp+10h] [xbp+10h]
  int v248;                  // [xsp+10h] [xbp+10h]
  int v249;                  // [xsp+18h] [xbp+18h]
  int v250;                  // [xsp+18h] [xbp+18h]
  int v251;                  // [xsp+20h] [xbp+20h]
  int v252;                  // [xsp+20h] [xbp+20h]
  int v253;                  // [xsp+28h] [xbp+28h]
  int v254;                  // [xsp+28h] [xbp+28h]
  int v255;                  // [xsp+30h] [xbp+30h]
  int v256;                  // [xsp+30h] [xbp+30h]
  int v257;                  // [xsp+38h] [xbp+38h]
  int v258;                  // [xsp+38h] [xbp+38h]
  int v259;                  // [xsp+40h] [xbp+40h]
  void *v260;                // [xsp+40h] [xbp+40h]
  int v261;                  // [xsp+48h] [xbp+48h]
  void *v262;                // [xsp+50h] [xbp+50h]
  int v263;                  // [xsp+58h] [xbp+58h]
  int v264;                  // [xsp+60h] [xbp+60h]
  int v265;                  // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v266; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v267; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v268; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v269; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v270; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v271; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v272; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v273; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v274; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v275; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v276; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v277; // [xsp+60h] [xbp+60h]
  int v278;                  // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v279; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v280; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v281; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v282; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v283; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v284; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v285; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v286; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v287; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v288; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v289; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v290; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v291; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v292; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v293; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v294; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v295; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v296; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v297; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v298; // [xsp+60h] [xbp+60h]
  int v299;                  // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v300; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v301; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v302; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v303; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v304; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v305; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v306; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v307; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v308; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v309; // [xsp+60h] [xbp+60h]
  int v310;                  // [xsp+68h] [xbp+68h]
  __int64 v311;              // [xsp+68h] [xbp+68h]
  __int64 v312;              // [xsp+68h] [xbp+68h]
  __int64 v313;              // [xsp+68h] [xbp+68h]
  __int64 v314;              // [xsp+68h] [xbp+68h]
  __int64 v315;              // [xsp+68h] [xbp+68h]
  void *v316;                // [xsp+70h] [xbp+70h]
  void *v317[2];             // [xsp+80h] [xbp+80h] BYREF
  _BYTE v318[16];            // [xsp+90h] [xbp+90h] BYREF

  v2 = *((_DWORD *)this + 4);
  v3 = (_QWORD *)*((_QWORD *)this + 1);
  g_DEVICE_ID = v2;
  g_maxClockFreq =
      (*(double(__fastcall **)(_QWORD))(*(_QWORD *)*v3 + 96LL))(*v3);
  if (*(double *)&g_maxClockFreq <= 0.0) {
    if ((unsigned int)(g_DEVICE_ID - 31) > 0xC) {
      v242 = 0.0;
      v241 = 0LL;
    } else {
      v241 = CSWTCH_455[g_DEVICE_ID - 31];
      v242 = (double)(int)v241;
    }
    g_maxClockFreq = *(_QWORD *)&v242;
    g_maxClockFreqIsDefault = 1;
    util::Logger::WriteFormatted(
        2LL,
        "Failed to query the max GPU frequency. Falling back to the default "
        "value for this GPU (%u Hz).",
        v241);
  }
  v4 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v5 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v5, 0, *((hwl::MetricsMonitor **)this + 1), "GPU General",
                    "Basic GPU metrics.");
  hwl::MetricsMonitor::addProfileMetric(v4, v5);
  v6 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v7 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::ClocksPerSecond::ClocksPerSecond(
    (int)v7,
    *((_QWORD *)this + 1),
    v8,
    v9,
    v10,
    v11,
    v12,
    v13,
    v243,
    v245,
    v247,
    v249,
    v251,
    v253,
    v255,
    v257,
    v259,
    v261,
    v262,
    v263,
    v264,
    v310,
    v316);
  hwl::MetricsMonitor::addProfileMetric(v6, v7);
  v14 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v15 = (A7xMetric *)operator new(0x158uLL);
  v16 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_BUSY");
  A7xMetric::A7xMetric(
      v15, 2LL, v16, "% Busy",
      "Percentage utilization of the GPU at the current clock rate.\n"
      "This metric can provide you with a sense of how much time the GPU could "
      "be performing more work but is not. For a ty"
      "pical game / fullscreen application scenario you would want this value "
      "to be 100%.",
      v317, 4LL, 4294967273LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v15 = off_EF890;
  A7xMetric::selectCountable(v15, "RBBM", 6uLL, 0);
  A7xMetric::selectCountable(v15, "CP", 0LL, 1);
  hwl::MetricsMonitor::addProfileMetric(v14, v15);
  v17 = "Percentage utilization of the GPU based on the maximum clock rate.\n"
        "Note the actual maximum clock rate for this GPU could not be queried, "
        "so a default value for the GPU will be use"
        "d. This may result in slightly inaccurate metric values.";
  v18 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v19 = (A7xMetric *)operator new(0x158uLL);
  if (!g_maxClockFreqIsDefault)
    v17 = "Percentage utilization of the GPU based on the maximum clock rate.";
  v20 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "GPU_PERCENT_UTILIZATION");
  A7xMetric::A7xMetric(v19, 3LL, v20, "GPU % Utilization", v17, v317, 4LL,
                       4294967291LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v19 = off_EF8C8;
  A7xMetric::selectCountable(v19, "RBBM", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v18, v19);
  v21 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v22 = (A7xMetric *)operator new(0x158uLL);
  v23 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_CP_OVERHEAD");
  A7xMetric::A7xMetric(
      v22, 4LL, v23, "% CP Overhead",
      "Percentage of time that CP is busy and the GPU is idle.", v317, 4LL,
      4294967291LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v22 = off_EF900;
  A7xMetric::selectCountable(v22, "CP", 0LL, 1);
  A7xMetric::selectCountable(v22, "CP", 1uLL, 1);
  hwl::MetricsMonitor::addProfileMetric(v21, v22);
  v24 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v25 = (A7xMetric *)operator new(0x158uLL);
  v26 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "GPU_PERCENT_BUS_BUSY");
  A7xMetric::A7xMetric(
      v25, 5LL, v26, "GPU % Bus Busy",
      "Approximate Percentage of time the GPU's bus to system memoryis busy.",
      v317, 4LL, 4294967291LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v25 = off_EF938;
  A7xMetric::selectCountable(v25, "RBBM", 6uLL, 0);
  A7xMetric::selectCountable(v25, "UCHE", 1uLL, 0);
  A7xMetric::selectCountable(v25, 4LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v24, v25);
  v27 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v28 = (A7xMetric *)operator new(0x158uLL);
  v29 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "GPU_EXECUTION_TIME");
  A7xMetric::A7xMetric(v28, 6LL, v29, "GPU Execution Time (ns)",
                       "Time spent executing on the GPU, in nanoseconds.", v317,
                       2LL, 8LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v28 = off_EF970;
  A7xMetric::selectCountable(v28, "ALWAYSON", 0LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v27, v28);
  v30 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v31 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v31, 7, *((hwl::MetricsMonitor **)this + 1), "GPU Stalls",
                    "GPU metrics that measure stalls within the pipeline.");
  hwl::MetricsMonitor::addProfileMetric(v30, v31);
  if ((unsigned int)g_DEVICE_ID > 0x2B) {
    v41 = 8LL;
    v42 = 8;
    v265 = 9;
  } else if (((1LL << g_DEVICE_ID) & 0xC6E00000000LL) != 0) {
    v32 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v33 = (hwl::Metric *)operator new(0x158uLL);
    `anonymous namespace'::PercentBVHFetchStall::PercentBVHFetchStall(
      (int)v33,
      *((_QWORD *)this + 1),
      v34,
      v35,
      v36,
      v37,
      v38,
      v39,
      v244,
      v246,
      v248,
      v250,
      v252,
      v254,
      v256,
      v258,
      v260);
    v40 = v32;
    v41 = 9LL;
    hwl::MetricsMonitor::addProfileMetric(v40, v33);
    v42 = 9;
    v265 = 10;
  } else {
    v41 = 8LL;
    v42 = 8;
    v265 = 9;
  }
  v43 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v44 = (A7xMetric *)operator new(0x158uLL);
  v45 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_VERTEX_FETCH_STALL");
  A7xMetric::A7xMetric(
      v44, v41, v45, "% Vertex Fetch Stall",
      "Percentage of clock cycles where the GPU cannot make any more requests "
      "for vertex data.\n"
      "A high value for this metric implies the GPU cannot get vertex data "
      "from memory fast enough, and rendering performan"
      "ce may be negatively affected.",
      v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v44 = off_EF9E0;
  A7xMetric::selectCountable(v44, "PC", 2uLL, 0);
  A7xMetric::selectCountable(v44, "BV_PC", 2uLL, 0);
  A7xMetric::selectCountable(v44, "RBBM", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v43, v44);
  v46 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v47 = (A7xMetric *)operator new(0x158uLL);
  v48 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_TEXTURE_FETCH_STALL");
  A7xMetric::A7xMetric(
      v47, v265, v48, "% Texture Fetch Stall",
      "Percentage of clock cycles where the shader processors cannot make any "
      "more requests for texture data.\n"
      "A high value for this metric implies the shaders cannot get texture "
      "data from the texture pipe (L1, L2 cache or memo"
      "ry) fast enough, and rendering performance may be negatively affected.",
      v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v47 = off_EFA18;
  A7xMetric::selectCountable(v47, "SP", 4uLL, 0);
  A7xMetric::selectCountable(v47, "BV_SP", 4uLL, 0);
  A7xMetric::selectCountable(v47, "RBBM", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v46, v47);
  v266 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v49 = (A7xMetric *)operator new(0x158uLL);
  v50 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "L1_TEXTURE_CACHE_MISS_PER_PIXEL");
  A7xMetric::A7xMetric(
      v49, v42 + 2, v50, "L1 Texture Cache Miss Per Pixel",
      "Average number of Texture L1 cache misses per pixel.\n"
      "Lower values for this metric imply better memory coherency. If this "
      "value is high, consider using compressed texture"
      "s, reducing texture usage, etc.",
      v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v49 = off_EFA50;
  A7xMetric::selectCountable(v49, "TP", 7uLL, 0);
  A7xMetric::selectCountable(v49, "BV_TP", 7uLL, 0);
  A7xMetric::selectCountable(v49, 5LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v266, v49);
  v51 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v52 = (_anonymous_namespace_::PercentTextureL1Miss *)operator new(0x158uLL);
  `anonymous
      namespace'::PercentTextureL1Miss::PercentTextureL1Miss(v52, v42 + 3, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
          addProfileMetric(v51, v52);
  v267 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v53 = (A7xMetric *)operator new(0x158uLL);
  v54 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_TEXTURE_L2_MISS");
  A7xMetric::A7xMetric(
      v53, v42 + 4, v54, "% Texture L2 Miss",
      "Number of L2 texture cache misses divided by L2 texture cache "
      "requests.\n"
      "This metric does not consider how many texture requests are made per "
      "time period, but is simple miss to request ratio.",
      v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v53 = off_EFAC0;
  A7xMetric::selectCountable(v53, "UCHE", 4uLL, 0);
  A7xMetric::selectCountable(v53, "UCHE", 9uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v267, v53);
  v268 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v55 = (A7xMetric *)operator new(0x158uLL);
  v56 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_STALLED_ON_SYSTEM_MEMORY");
  A7xMetric::A7xMetric(
      v55, v42 + 5, v56, "% Stalled on System Memory",
      (const wchar_t *)"Percentage of cycles the L2 cache is stalled waiting "
                       "for data from system memory.");
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v55 = off_EFAF8;
  A7xMetric::selectCountable(v55, "UCHE", 1uLL, 0);
  A7xMetric::selectCountable(v55, "RBBM", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v268, v55);
  v57 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v58 = (_anonymous_namespace_::PercentICacheMiss *)operator new(0x158uLL);
  `anonymous
      namespace'::PercentICacheMiss::PercentICacheMiss(v58, v42 + 6, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
          addProfileMetric(v57, v58);
  v59 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v60 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v60, v42 + 7, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Primitive Processing",
                    "Metrics relating to primitive counts, rejection, etc.");
  hwl::MetricsMonitor::addProfileMetric(v59, v60);
  v61 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v62 = (_anonymous_namespace_::PreclippedPolygonsPerSecond *)operator new(
      0x158uLL);
  `anonymous namespace'::PreclippedPolygonsPerSecond::PreclippedPolygonsPerSecond(
    v62,
    v42 + 8,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v61, v62);
  v269 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v63 = (A7xMetric *)operator new(0x158uLL);
  v64 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_PRIMS_TRIVIALLY_REJECTED");
  A7xMetric::A7xMetric(
      v63, v42 + 9, v64, "% Prims Trivially Rejected",
      "Percentage of primitives that are trivially rejected.\n"
      "A primitive can be trivially rejected if it is outside the visible "
      "region of the render surface.  These primitives a"
      "re ignored by the rasterizer.",
      v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v63 = off_EFBA0;
  A7xMetric::selectCountable(v63, "TSE", 8uLL, 0);
  A7xMetric::selectCountable(v63, "TSE", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v269, v63);
  v270 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v65 = (A7xMetric *)operator new(0x158uLL);
  v311 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_PRIMS_CLIPPED");
  A7xMetric::A7xMetric(
      v65, v42 + 10, v311, "% Prims Clipped",
      "Percentage of primitives clipped by the GPU (where new primitives are "
      "generated).\n"
      "For a primitive to be clipped, it has to have a visible portion inside "
      "the viewport but extend outside the 'guardban"
      "d' - an area that surrounds the viewport and significantly reduces the "
      "number of primitives the hardware has to clip.",
      v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v65 = off_EFBD8;
  A7xMetric::selectCountable(v65, "TSE", 9uLL, 0);
  A7xMetric::selectCountable(v65, "TSE", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v270, v65);
  v271 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v66 = (A7xMetric *)operator new(0x158uLL);
  v312 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "AVERAGE_VERTICES_PER_POLYGON");
  A7xMetric::A7xMetric(
      v66, v42 + 11, v312, "Average Vertices / Polygon",
      "Average number of vertices per polygon.\nThis will be around 3 for "
      "triangles, and close to 1 for triangle strips.",
      v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v66 = off_EFC10;
  A7xMetric::selectCountable(v66, "PC", 0x19uLL, 0);
  A7xMetric::selectCountable(v66, "BV_PC", 0x19uLL, 0);
  A7xMetric::selectCountable(v66, "TSE", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v271, v66);
  v272 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v67 =
      (_anonymous_namespace_::ReusedVerticesPerSecond *)operator new(0x158uLL);
  `anonymous namespace'::ReusedVerticesPerSecond::ReusedVerticesPerSecond(
    v67,
    v42 + 12,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v272, v67);
  v273 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v68 = (A7xMetric *)operator new(0x158uLL);
  v313 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "AVERAGE_POLYGON_AREA");
  A7xMetric::A7xMetric(
      v68, v42 + 13, v313, "Average Polygon Area",
      "Average number of pixels per polygon.\n"
      "Adreno's binning architecture will count a primitive for each 'bin' it "
      "covers, so this metric may not exactly match expectations.",
      v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v68 = off_EFC80;
  A7xMetric::selectCountable(v68, "TSE", 0xEuLL, 0);
  A7xMetric::selectCountable(v68, 5LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v273, v68);
  v274 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v69 = (A7xMetric *)operator new(0x158uLL);
  v70 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_LRZ_BUSY");
  A7xMetric::A7xMetric(v69, v42 + 14, v70, "% LRZ Busy",
                       "Percentage of time the low resolution Z (LRZ) block is "
                       "busy compared to the total GPU activity.",
                       v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v69 = off_EFCB8;
  A7xMetric::selectCountable(v69, "RBBM", 6uLL, 0);
  A7xMetric::selectCountable(v69, "LRZ", 0LL, 0);
  A7xMetric::selectCountable(v69, "BV_LRZ", 0LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v274, v69);
  v275 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v71 = (A7xMetric *)operator new(0x158uLL);
  v314 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "LRZ_PIXELS_KILLED");
  A7xMetric::A7xMetric(
      v71, v42 + 15, v314, "LRZ Pixels Killed",
      "Number of pixels killed as a result of low resolution Z (LRZ) tests. "
      "This metric will approach 0 when LRZ is not abl"
      "e to be utilized for any reason.",
      v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v71 = off_EFCF0;
  A7xMetric::selectCountable(v71, "LRZ", 0x11uLL, 0);
  A7xMetric::selectCountable(v71, "LRZ", 0x12uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v275, v71);
  v276 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v72 = (A7xMetric *)operator new(0x158uLL);
  v73 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "LRZ_PRIMS_KILLED");
  A7xMetric::A7xMetric(v72, v42 + 16, v73, "LRZ Prims Killed",
                       "Number of primitives killed as a result of low "
                       "resolution Z (LRZ) tests.",
                       v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v72 = off_EFD28;
  A7xMetric::selectCountable(v72, "BV_LRZ", 0xCuLL, 0);
  v74 = v72;
  v75 = v42 + 18;
  hwl::MetricsMonitor::addProfileMetric(v276, v74);
  v277 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v76 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v76, v42 + 17, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Shader Processing",
                    "Metrics related to GPU shader processing.");
  hwl::MetricsMonitor::addProfileMetric(v277, v76);
  if ((unsigned int)g_DEVICE_ID <= 0x2B &&
      ((1LL << g_DEVICE_ID) & 0xC6E00000000LL) != 0) {
    v77 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v78 = (_anonymous_namespace_::PercentRTUBusy *)operator new(0x158uLL);
    `anonymous
        namespace'::PercentRTUBusy::PercentRTUBusy(v78, v42 + 18, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v77, v78);
    v79 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v80 = (_anonymous_namespace_::RTURayBoxIntersectionsPerInstruction *)
        operator new(0x158uLL);
    `anonymous namespace'::RTURayBoxIntersectionsPerInstruction::RTURayBoxIntersectionsPerInstruction(
      v80,
      v42 + 19,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v79, v80);
    v278 = v42 + 21;
    v81 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v82 = (_anonymous_namespace_::RTURayTriangleIntersectionsPerInstruction *)
        operator new(0x158uLL);
    `anonymous namespace'::RTURayTriangleIntersectionsPerInstruction::RTURayTriangleIntersectionsPerInstruction(
      v82,
      v42 + 20,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v81, v82);
    v75 = v42 + 22;
    v83 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v84 = (_anonymous_namespace_::AvgBVHFetchLatencyCycles *)operator new(
        0x158uLL);
    `anonymous namespace'::AvgBVHFetchLatencyCycles::AvgBVHFetchLatencyCycles(
      v84,
      v278,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v83, v84);
  }
  v279 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v85 = (A7xMetric *)operator new(0x158uLL);
  v315 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_SHADERS_BUSY");
  A7xMetric::A7xMetric(
      v85, v75, v315, "% Shaders Busy",
      (const wchar_t *)"Percentage of time that all Shader cores are busy.");
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v85 = off_EFE40;
  A7xMetric::selectCountable(v85, "SP", 0LL, 1);
  A7xMetric::selectCountable(v85, "TP", 0LL, 1);
  A7xMetric::selectCountable(v85, "RBBM", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v279, v85);
  v280 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v86 = (A7xMetric *)operator new(0x158uLL);
  v87 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_SHADERS_STALLED");
  A7xMetric::A7xMetric(
      v86, v75 + 1, v87, "% Shaders Stalled",
      (const wchar_t *)"Percentage of time that all shader cores are idle with "
                       "at least one active wave.");
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v86 = off_EFE78;
  A7xMetric::selectCountable(v86, "SP", 7uLL, 1);
  A7xMetric::selectCountable(v86, "RBBM", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v280, v86);
  v88 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v89 =
      (_anonymous_namespace_::VerticesShadedPerSecond *)operator new(0x158uLL);
  `anonymous namespace'::VerticesShadedPerSecond::VerticesShadedPerSecond(
    v89,
    v75 + 2,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v88, v89);
  v90 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v91 =
      (_anonymous_namespace_::FragmentsShadedPerSecond *)operator new(0x158uLL);
  `anonymous namespace'::FragmentsShadedPerSecond::FragmentsShadedPerSecond(
    v91,
    v75 + 3,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v90, v91);
  v92 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v93 = (_anonymous_namespace_::VertexInstructionsPerSecond *)operator new(
      0x158uLL);
  `anonymous namespace'::VertexInstructionsPerSecond::VertexInstructionsPerSecond(
    v93,
    v75 + 4,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v92, v93);
  v94 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v95 = (_anonymous_namespace_::FragmentInstructionsPerSecond *)operator new(
      0x158uLL);
  `anonymous namespace'::FragmentInstructionsPerSecond::FragmentInstructionsPerSecond(
    v95,
    v75 + 5,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v94, v95);
  v96 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v97 =
      (_anonymous_namespace_::FragmentALUInstructionsPerSec_Full *)operator new(
          0x158uLL);
  `anonymous namespace'::FragmentALUInstructionsPerSec_Full::FragmentALUInstructionsPerSec_Full(
    v97,
    v75 + 6,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v96, v97);
  v98 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v99 =
      (_anonymous_namespace_::FragmentALUInstructionsPerSec_Half *)operator new(
          0x158uLL);
  `anonymous namespace'::FragmentALUInstructionsPerSec_Half::FragmentALUInstructionsPerSec_Half(
    v99,
    v75 + 7,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v98, v99);
  v100 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v101 = (_anonymous_namespace_::FragmentInterpolationInstructionsPerSecond *)
      operator new(0x158uLL);
  `anonymous namespace'::FragmentInterpolationInstructionsPerSecond::FragmentInterpolationInstructionsPerSecond(
    v101,
    v75 + 8,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v100, v101);
  v102 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v103 =
      (_anonymous_namespace_::FragmentEFUInstructionsPerSecond *)operator new(
          0x158uLL);
  `anonymous namespace'::FragmentEFUInstructionsPerSecond::FragmentEFUInstructionsPerSecond(
    v103,
    v75 + 9,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v102, v103);
  v104 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v105 = (_anonymous_namespace_::TexturesPerVertex *)operator new(0x158uLL);
  `anonymous
      namespace'::TexturesPerVertex::TexturesPerVertex(v105, v75 + 10, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
          addProfileMetric(v104, v105);
  v281 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v106 = (A7xMetric *)operator new(0x158uLL);
  v107 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "TEXTURES_PER_FRAGMENT");
  A7xMetric::A7xMetric(v106, v75 + 11, v107, "Textures / Fragment",
                       "Average number of textures referenced per fragment.",
                       v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v106 = off_F00A8;
  A7xMetric::selectCountable(v106, "SP", 0x21uLL, 0);
  A7xMetric::selectCountable(v106, "TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v106, 5LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v281, v106);
  v108 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v109 = (_anonymous_namespace_::ALUPerVertex *)operator new(0x158uLL);
  `anonymous
      namespace'::ALUPerVertex::ALUPerVertex(v109, v75 + 12, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
          addProfileMetric(v108, v109);
  v282 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v110 = (A7xMetric *)operator new(0x158uLL);
  v111 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "ALU_PER_FRAGMENT");
  A7xMetric::A7xMetric(
      v110, v75 + 13, v111, "ALU / Fragment",
      "Average number of scalar fragment shader ALU instructions issued per "
      "shaded fragment, expressed as full precision AL"
      "Us (2 mediump = 1 fullp).\n"
      "Includes interpolation instruction.  Does not include vertex shader "
      "instructions.",
      v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v110 = off_F0118;
  A7xMetric::selectCountable(v110, "SP", 0x28uLL, 0);
  A7xMetric::selectCountable(v110, "SP", 0x29uLL, 0);
  A7xMetric::selectCountable(v110, 0LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v282, v110);
  v283 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v112 = (A7xMetric *)operator new(0x158uLL);
  v113 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "EFU_PER_FRAGMENT");
  A7xMetric::A7xMetric(v112, v75 + 14, v113, "EFU / Fragment",
                       "Average number of scalar fragment shader EFU "
                       "instructions issued per shaded fragment.\n"
                       "Does not include Vertex EFU instructions",
                       v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v112 = off_F0150;
  A7xMetric::selectCountable(v112, "SP", 0x27uLL, 0);
  A7xMetric::selectCountable(v112, 0LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v283, v112);
  v284 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v114 = (A7xMetric *)operator new(0x158uLL);
  v115 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "EFU_PER_VERTEX");
  A7xMetric::A7xMetric(v114, v75 + 15, v115, "EFU / Vertex",
                       "Average number of scalar vertex shader EFU "
                       "instructions issued per shaded vertex.\n"
                       "Does not include fragment EFU instructions",
                       v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v114 = off_F0188;
  A7xMetric::selectCountable(v114, "PC", 0x19uLL, 0);
  A7xMetric::selectCountable(v114, "BV_PC", 0x19uLL, 0);
  A7xMetric::selectCountable(v114, "SP", 0x22uLL, 0);
  A7xMetric::selectCountable(v114, "BV_SP", 0x22uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v284, v114);
  v285 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v116 = (A7xMetric *)operator new(0x158uLL);
  v117 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317,
                            "INTERPOLATION_INSTRUCTIONS_PER_FRAGMENT");
  A7xMetric::A7xMetric(v116, v75 + 16, v117,
                       "Interpolation Instructions / Fragment",
                       "Average number of barycentric interpolation scalar "
                       "instructions issued per shaded fragment.",
                       v317, 2LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v116 = off_F01C0;
  A7xMetric::selectCountable(v116, "SP", 0x2AuLL, 0);
  A7xMetric::selectCountable(v116, 0LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v285, v116);
  v286 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v118 = (A7xMetric *)operator new(0x158uLL);
  v119 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_TIME_SHADING_FRAGMENTS");
  A7xMetric::A7xMetric(v118, v75 + 17, v119, "% Time Shading Fragments",
                       "Amount of time spent shading fragments compared to the "
                       "total time spent shading everything.",
                       v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v118 = off_F01F8;
  A7xMetric::selectCountable(v118, "SP", 0x4AuLL, 0);
  A7xMetric::selectCountable(v118, "SP", 0x4CuLL, 0);
  A7xMetric::selectCountable(v118, "BV_SP", 0x4CuLL, 0);
  A7xMetric::selectCountable(v118, "SP", 0x4EuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v286, v118);
  v287 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v120 = (A7xMetric *)operator new(0x158uLL);
  v121 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_TIME_SHADING_VERTICES");
  A7xMetric::A7xMetric(v120, v75 + 18, v121, "% Time Shading Vertices",
                       "Amount of time spent shading vertices compared to the "
                       "total time spent shading everything.",
                       v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v120 = off_F0230;
  A7xMetric::selectCountable(v120, "SP", 0x4AuLL, 0);
  A7xMetric::selectCountable(v120, "BV_SP", 0x4AuLL, 0);
  A7xMetric::selectCountable(v120, "SP", 0x4CuLL, 0);
  A7xMetric::selectCountable(v120, "BV_SP", 0x4CuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v287, v120);
  v288 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v122 = (A7xMetric *)operator new(0x158uLL);
  v123 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_TIME_COMPUTE");
  A7xMetric::A7xMetric(v122, v75 + 19, v123, "% Time Compute",
                       "Amount of time spent in compute work compared to the "
                       "total time spent shading everything.",
                       v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v122 = off_F0268;
  A7xMetric::selectCountable(v122, "SP", 0x4AuLL, 0);
  A7xMetric::selectCountable(v122, "SP", 0x4CuLL, 0);
  A7xMetric::selectCountable(v122, "BV_SP", 0x4CuLL, 0);
  A7xMetric::selectCountable(v122, "SP", 0x4EuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v288, v122);
  v124 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v125 =
      (_anonymous_namespace_::PercentShaderALUCapacityUtilized *)operator new(
          0x158uLL);
  `anonymous namespace'::PercentShaderALUCapacityUtilized::PercentShaderALUCapacityUtilized(
    v125,
    v75 + 20,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v124, v125);
  v289 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v126 = (A7xMetric *)operator new(0x158uLL);
  v127 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_KERNEL_ALU_CAPACITY_UTILIZED");
  A7xMetric::A7xMetric(
      v126, v75 + 21, v127, "% Kernel ALU Capacity Utilized",
      "Percent of maximum kernel capacity (ALU operations) utilized.\n"
      "For each cycle that the ALUs are working, the average percentage of the "
      "total ALU capacity that is utilized for that cycle.",
      v317, 4LL, 16LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v126 = off_F02D8;
  A7xMetric::selectCountable(v126, "SP", 0LL, 1);
  A7xMetric::selectCountable(v126, "SP", 0x28uLL, 0);
  A7xMetric::selectCountable(v126, "SP", 0x29uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v289, v126);
  v290 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v128 = (A7xMetric *)operator new(0x158uLL);
  v129 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_TIME_ALUS_WORKING");
  A7xMetric::A7xMetric(
      v128, v75 + 22, v129, "% Time ALUs Working",
      "Percentage of time the ALUs are working while the Shaders are busy.",
      v317, 4LL, 0xFFFFFFFFLL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v128 = off_F0310;
  A7xMetric::selectCountable(v128, "SP", 0LL, 1);
  A7xMetric::selectCountable(v128, "SP", 1uLL, 1);
  hwl::MetricsMonitor::addProfileMetric(v290, v128);
  v291 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v130 = (A7xMetric *)operator new(0x158uLL);
  v131 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_TIME_EFUS_WORKING");
  A7xMetric::A7xMetric(
      v130, v75 + 23, v131, "% Time EFUs Working",
      "Percentage of time the EFUs are working while the Shaders are busy.",
      v317, 4LL, 0xFFFFFFFFLL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v130 = off_F0348;
  A7xMetric::selectCountable(v130, "SP", 0LL, 1);
  A7xMetric::selectCountable(v130, "SP", 2uLL, 1);
  hwl::MetricsMonitor::addProfileMetric(v291, v130);
  v292 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v132 = (A7xMetric *)operator new(0x158uLL);
  v133 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_NEAREST_FILTERED");
  A7xMetric::A7xMetric(
      v132, v75 + 24, v133, "% Nearest Filtered",
      "Percent of texels filtered using the 'Nearest' sampling method.", v317,
      4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v132 = off_F0380;
  A7xMetric::selectCountable(v132, "TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v132, "BV_TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v132, "TP", 0x19uLL, 0);
  A7xMetric::selectCountable(v132, "BV_TP", 0x19uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v292, v132);
  v293 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v134 = (A7xMetric *)operator new(0x158uLL);
  v135 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_LINEAR_FILTERED");
  A7xMetric::A7xMetric(
      v134, v75 + 25, v135, "% Linear Filtered",
      "Percent of texels filtered using the 'Linear' sampling method.", v317,
      4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v134 = off_F03B8;
  A7xMetric::selectCountable(v134, "TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v134, "BV_TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v134, "TP", 0x1AuLL, 0);
  A7xMetric::selectCountable(v134, "BV_TP", 0x1AuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v293, v134);
  v294 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v136 = (A7xMetric *)operator new(0x158uLL);
  v137 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_ANISOTROPIC_FILTERED");
  A7xMetric::A7xMetric(v136, v75 + 26, v137, "% Anisotropic Filtered", v138);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v136 = off_F03F0;
  A7xMetric::selectCountable(v136, "TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v136, "BV_TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v136, "TP", 0x1CuLL, 0);
  A7xMetric::selectCountable(v136, "BV_TP", 0x1CuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v294, v136);
  v295 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v139 = (A7xMetric *)operator new(0x158uLL);
  v140 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_NON_BASE_LEVEL_TEXTURES");
  A7xMetric::A7xMetric(v139, v75 + 27, v140, "% Non-Base Level Textures",
                       "Percent of texels coming from a non-base MIP level.",
                       v317, 4LL, 4294967279LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v139 = off_F0428;
  A7xMetric::selectCountable(v139, "TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v139, "BV_TP", 0xAuLL, 0);
  A7xMetric::selectCountable(v139, "TP", 0x1DuLL, 0);
  A7xMetric::selectCountable(v139, "BV_TP", 0x1DuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v295, v139);
  v296 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v141 = (A7xMetric *)operator new(0x158uLL);
  v142 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_TEXTURE_PIPES_BUSY");
  A7xMetric::A7xMetric(v141, v75 + 28, v142, "% Texture Pipes Busy",
                       "Percentage of time that any texture pipe is busy.",
                       v317, 4LL, 0xFFFFFFFFLL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v141 = off_F0460;
  A7xMetric::selectCountable(v141, "TP", 0LL, 1);
  A7xMetric::selectCountable(v141, "RBBM", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v296, v141);
  v297 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v143 = (A7xMetric *)operator new(0x158uLL);
  v144 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_WAVE_CONTEXT_OCCUPANCY");
  A7xMetric::A7xMetric(
      v143, v75 + 29, v144, "% Wave Context Occupancy",
      "Average percentage of wave context occupancy per cycle.", v317, 4LL,
      0xFFFFFFFFLL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v143 = off_F0498;
  A7xMetric::selectCountable(v143, "SP", 8uLL, 0);
  A7xMetric::selectCountable(v143, "SP", 9uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v297, v143);
  v145 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v146 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v146, v75 + 30, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Memory Stats", "GPU memory access related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v145, v146);
  v298 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  if ((g_DEVICE_ID & 0xFFFFFFFB) == 34) {
    v228 = (_anonymous_namespace_::ReadTotalBW *)operator new(0x158uLL);
    `anonymous
        namespace'::ReadTotalBW::ReadTotalBW(v228, v75 + 31, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v298, v228);
    v229 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v230 = (_anonymous_namespace_::WriteTotalBW *)operator new(0x158uLL);
    `anonymous
        namespace'::WriteTotalBW::WriteTotalBW(v230, v75 + 32, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v229, v230);
    v231 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v232 =
        (_anonymous_namespace_::VertexMemoryRead_BytesPerSecond *)operator new(
            0x158uLL);
    `anonymous namespace'::VertexMemoryRead_BytesPerSecond::VertexMemoryRead_BytesPerSecond(
      v232,
      v75 + 33,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v231, v232);
    v233 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v234 = (_anonymous_namespace_::SPMemoryRead_BytesPerSecond *)operator new(
        0x158uLL);
    `anonymous namespace'::SPMemoryRead_BytesPerSecond::SPMemoryRead_BytesPerSecond(
      v234,
      v75 + 34,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v233, v234);
    v235 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v236 = (_anonymous_namespace_::AvgBytesPerFragment *)operator new(0x158uLL);
    `anonymous
        namespace'::AvgBytesPerFragment::AvgBytesPerFragment(v236, v75 + 35, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v235, v236);
    v237 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v238 = (_anonymous_namespace_::AvgBytesPerVertex *)operator new(0x158uLL);
    `anonymous
        namespace'::AvgBytesPerVertex::AvgBytesPerVertex(v238, v75 + 36, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v237, v238);
    v299 = v75 + 38;
    v239 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v240 = (_anonymous_namespace_::VisStreamWrites_BytesPersec *)operator new(
        0x158uLL);
    `anonymous namespace'::VisStreamWrites_BytesPersec::VisStreamWrites_BytesPersec(
      v240,
      v75 + 37,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v239, v240);
    v164 = v75 + 39;
  } else {
    v147 = (_anonymous_namespace_::ReadTotalBW *)operator new(0x158uLL);
    `anonymous
        namespace'::ReadTotalBW::ReadTotalBW(v147, v75 + 31, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v298, v147);
    v148 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v149 = (_anonymous_namespace_::WriteTotalBW *)operator new(0x158uLL);
    `anonymous
        namespace'::WriteTotalBW::WriteTotalBW(v149, v75 + 32, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v148, v149);
    v150 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v151 = (_anonymous_namespace_::TextureMemoryReadBW_BytesPerSecond *)
        operator new(0x158uLL);
    `anonymous namespace'::TextureMemoryReadBW_BytesPerSecond::TextureMemoryReadBW_BytesPerSecond(
      v151,
      v75 + 33,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v150, v151);
    v152 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v153 = (_anonymous_namespace_::UBWCTextureMemoryReadBW_BytesPerSecond *)
        operator new(0x158uLL);
    `anonymous namespace'::UBWCTextureMemoryReadBW_BytesPerSecond::UBWCTextureMemoryReadBW_BytesPerSecond(
      v153,
      v75 + 34,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v152, v153);
    v154 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v155 =
        (_anonymous_namespace_::VertexMemoryRead_BytesPerSecond *)operator new(
            0x158uLL);
    `anonymous namespace'::VertexMemoryRead_BytesPerSecond::VertexMemoryRead_BytesPerSecond(
      v155,
      v75 + 35,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v154, v155);
    v156 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v157 = (_anonymous_namespace_::SPMemoryRead_BytesPerSecond *)operator new(
        0x158uLL);
    `anonymous namespace'::SPMemoryRead_BytesPerSecond::SPMemoryRead_BytesPerSecond(
      v157,
      v75 + 36,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v156, v157);
    v158 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v159 = (_anonymous_namespace_::AvgBytesPerFragment *)operator new(0x158uLL);
    `anonymous
        namespace'::AvgBytesPerFragment::AvgBytesPerFragment(v159, v75 + 37, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v158, v159);
    v160 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v161 = (_anonymous_namespace_::AvgBytesPerVertex *)operator new(0x158uLL);
    `anonymous
        namespace'::AvgBytesPerVertex::AvgBytesPerVertex(v161, v75 + 38, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
            addProfileMetric(v160, v161);
    v299 = v75 + 40;
    v162 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
    v163 = (_anonymous_namespace_::VisStreamWrites_BytesPersec *)operator new(
        0x158uLL);
    `anonymous namespace'::VisStreamWrites_BytesPersec::VisStreamWrites_BytesPersec(
      v163,
      v75 + 39,
      *((hwl::MetricsMonitor **)this + 1));
    hwl::MetricsMonitor::addProfileMetric(v162, v163);
    v164 = v75 + 41;
  }
  v165 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v166 =
      (_anonymous_namespace_::AvgMemoryLatencyCycles *)operator new(0x158uLL);
  `anonymous
      namespace'::AvgMemoryLatencyCycles::AvgMemoryLatencyCycles(v166, v299, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
          addProfileMetric(v165, v166);
  v167 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v168 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v168, v164, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Preemption", "GPU preemption related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v167, v168);
  v169 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v170 = (_anonymous_namespace_::PreemptionsPerSecond *)operator new(0x158uLL);
  `anonymous
      namespace'::PreemptionsPerSecond::PreemptionsPerSecond(v170, v164 + 1, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
          addProfileMetric(v169, v170);
  v171 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v172 = (_anonymous_namespace_::AvgPreemptionDelay *)operator new(0x158uLL);
  `anonymous
      namespace'::AvgPreemptionDelay::AvgPreemptionDelay(v172, v164 + 2, *((hwl::MetricsMonitor **)this + 1)); hwl:: MetricsMonitor::
          addProfileMetric(v171, v172);
  v173 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v174 = (_anonymous_namespace_::AvgPreemptionSaveTime *)operator new(0x158uLL);
  `anonymous namespace'::AvgPreemptionSaveTime::AvgPreemptionSaveTime(
    v174,
    v164 + 3,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v173, v174);
  v175 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v176 =
      (_anonymous_namespace_::AvgPreemptionRestoreTime *)operator new(0x158uLL);
  `anonymous namespace'::AvgPreemptionRestoreTime::AvgPreemptionRestoreTime(
    v176,
    v164 + 4,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v175, v176);
  v177 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v178 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v178, v164 + 5, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Compute", "GPU compute related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v177, v178);
  v300 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v179 = (A7xMetric *)operator new(0x158uLL);
  v180 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_COMPUTE_KERNEL_LOAD_CYCLES");
  A7xMetric::A7xMetric(v179, v164 + 6, v180, "% Kernel Load Cycles",
                       "Percentage of cycles used for a compute kernel "
                       "loading; excludes execution cycles.",
                       v317, 4LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v179 = off_F07E0;
  A7xMetric::selectCountable(v179, "CP", 0LL, 1);
  A7xMetric::selectCountable(v179, "SP", 0LL, 1);
  A7xMetric::selectCountable(v179, "RBBM", 6uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v300, v179);
  v301 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v181 = (A7xMetric *)operator new(0x158uLL);
  v182 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_GLOBAL_BUFFER_READ_L2_HIT");
  A7xMetric::A7xMetric(v181, v164 + 7, v182, "% Global Buffer Read L2 Hit",
                       v183);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v181 = off_F0818;
  A7xMetric::selectCountable(v181, "UCHE", 8uLL, 0);
  A7xMetric::selectCountable(v181, "UCHE", 0xDuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v301, v181);
  v302 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v184 = (A7xMetric *)operator new(0x158uLL);
  v185 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_GLOBAL_BUFFER_WRITE_L2_HIT");
  A7xMetric::A7xMetric(v184, v164 + 8, v185, "% Global Buffer Write L2 Hit",
                       v186);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v184 = off_F0850;
  A7xMetric::selectCountable(v184, "UCHE", 0x12uLL, 0);
  A7xMetric::selectCountable(v184, "UCHE", 0xFuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v302, v184);
  v187 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v188 = (A7xMetric *)operator new(0x158uLL);
  v189 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_IMAGE_READ_L2_HIT");
  A7xMetric::A7xMetric(
      v188, v164 + 9, v189, "% Image Read L2 Hit",
      "Percentage of total image read requests that were fulfilled by L2 cache "
      "hit which is populated by looking at the num"
      "ber of read requests that were forwarded to VBIF to read from the "
      "system memory.",
      v317, 4LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v188 = off_F0888;
  A7xMetric::selectCountable(v188, "UCHE", 4uLL, 0);
  A7xMetric::selectCountable(v188, "UCHE", 9uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v187, v188);
  v303 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v190 = (A7xMetric *)operator new(0x158uLL);
  v191 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "LOCAL_MEMORY_ATOMIC_INSTRUCTIONS");
  A7xMetric::A7xMetric(v190, v164 + 10, v191,
                       "Local Memory Atomic Instructions",
                       "Number of Local Memory Atomic Instructions executed by "
                       "SP during a given sample period.",
                       v317, 2LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v190 = off_F08C0;
  A7xMetric::selectCountable(v190, "SP", 0x1DuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v303, v190);
  v304 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v192 = (A7xMetric *)operator new(0x158uLL);
  v193 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "GLOBAL_MEMORY_ATOMIC_INSTRUCTIONS");
  A7xMetric::A7xMetric(v192, v164 + 11, v193,
                       "Global Memory Atomic Instructions",
                       "Number of Global Memory Atomic Instructions executed "
                       "by SP during a given sample period.",
                       v317, 2LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v192 = off_F08F8;
  A7xMetric::selectCountable(v192, "SP", 0x20uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v304, v192);
  v305 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v194 = (A7xMetric *)operator new(0x158uLL);
  v195 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "LOCAL_MEMORY_LOAD_INSTRUCTIONS");
  A7xMetric::A7xMetric(v194, v164 + 12, v195, "Local Memory Load Instructions",
                       "Number of Local Memory Load Instructions executed by "
                       "SP during a given sample period.",
                       v317, 2LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v194 = off_F0930;
  A7xMetric::selectCountable(v194, "SP", 0x1BuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v305, v194);
  v306 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v196 = (A7xMetric *)operator new(0x158uLL);
  v197 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "NUM_GLOBAL_MEMORY_LOAD_INSTRUCTIONS");
  A7xMetric::A7xMetric(v196, v164 + 13, v197, "Global Memory Load Instructions",
                       "Number of Global Memory Load Instructions executed by "
                       "SP during a given sample period.",
                       v317, 2LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v196 = off_F0968;
  A7xMetric::selectCountable(v196, "SP", 0x1EuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v306, v196);
  v307 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v198 = (A7xMetric *)operator new(0x158uLL);
  v199 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "LOCAL_MEMORY_STORE_INSTRUCTIONS");
  A7xMetric::A7xMetric(v198, v164 + 14, v199, "Local Memory Store Instructions",
                       "Number of Local Memory Store Instructions executed by "
                       "SP during a given sample period.",
                       v317, 2LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v198 = off_F09A0;
  A7xMetric::selectCountable(v198, "SP", 0x1CuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v307, v198);
  v308 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v200 = (A7xMetric *)operator new(0x158uLL);
  v201 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "GLOBAL_MEMORY_STORE_INSTRUCTIONS");
  A7xMetric::A7xMetric(v200, v164 + 15, v201,
                       "Global Memory Store Instructions",
                       "Number of Global Memory Store Instructions executed by "
                       "SP during a given sample period.",
                       v317, 2LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v200 = off_F09D8;
  A7xMetric::selectCountable(v200, "SP", 0x1FuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v308, v200);
  v202 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v203 =
      (_anonymous_namespace_::AvgLoadStoreInstructionsPerCycle *)operator new(
          0x158uLL);
  `anonymous namespace'::AvgLoadStoreInstructionsPerCycle::AvgLoadStoreInstructionsPerCycle(
    v203,
    v164 + 16,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v202, v203);
  v309 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v204 = (A7xMetric *)operator new(0x158uLL);
  v205 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "LOAD_STORE_UTILIZATION");
  A7xMetric::A7xMetric(v204, v164 + 17, v205, "Load-Store Utilization",
                       "Percentage of the Load-Store unit is utilized compared "
                       "to theoretical Load/Store throughput.",
                       v317, 4LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v204 = off_F0A48;
  A7xMetric::selectCountable(v204, "SP", 0x3FuLL, 1);
  A7xMetric::selectCountable(v204, "SP", 0LL, 1);
  hwl::MetricsMonitor::addProfileMetric(v309, v204);
  v206 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v207 = (A7xMetric *)operator new(0x158uLL);
  v208 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "PERCENT_L1_HIT");
  A7xMetric::A7xMetric(
      v207, v164 + 18, v208, "% L1 Hit",
      "Percentage of L1 texture cache requests that were hits.", v317, 4LL,
      19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v207 = off_F0A80;
  A7xMetric::selectCountable(v207, "TP", 6uLL, 0);
  A7xMetric::selectCountable(v207, "TP", 7uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v206, v207);
  v209 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v210 = (A7xMetric *)operator new(0x158uLL);
  v211 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "BYTES_DATA_WRITE_REQUESTED");
  A7xMetric::A7xMetric(v210, v164 + 19, v211, "Bytes Data Write Requested",
                       "Number of bytes requested to be written by the GPU.",
                       v317, 2LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v210 = off_F0AB8;
  A7xMetric::selectCountable(v210, "UCHE", 0xFuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v209, v210);
  v212 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v213 = (A7xMetric *)operator new(0x158uLL);
  v214 = *((_QWORD *)this + 1);
  std::string::basic_string((int)v317, "BYTES_DATA_ACTUALLY_WRITTEN");
  A7xMetric::A7xMetric(v213, v164 + 20, v214, "Bytes Data Actually Written",
                       "Number of bytes requested to be written by the GPU",
                       v317, 2LL, 19LL);
  if (v317[0] != v318)
    operator delete(v317[0]);
  *(_QWORD *)v213 = off_F0AF0;
  A7xMetric::selectCountable(v213, "UCHE", 0x12uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v212, v213);
  v215 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v216 = (_anonymous_namespace_::GlobalBufferDataReadRequestBW *)operator new(
      0x158uLL);
  `anonymous namespace'::GlobalBufferDataReadRequestBW::GlobalBufferDataReadRequestBW(
    v216,
    v164 + 21,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v215, v216);
  v217 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v218 = (_anonymous_namespace_::GlobalImageDataReadRequestBW *)operator new(
      0x158uLL);
  `anonymous namespace'::GlobalImageDataReadRequestBW::GlobalImageDataReadRequestBW(
    v218,
    v164 + 22,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v217, v218);
  v219 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v220 =
      (_anonymous_namespace_::GlobalBufferDataReadBW *)operator new(0x158uLL);
  `anonymous namespace'::GlobalBufferDataReadBW::GlobalBufferDataReadBW(
    v220,
    v164 + 23,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v219, v220);
  v221 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v222 =
      (_anonymous_namespace_::GlobalImageUncompressedDataReadBW *)operator new(
          0x158uLL);
  `anonymous namespace'::GlobalImageUncompressedDataReadBW::GlobalImageUncompressedDataReadBW(
    v222,
    v164 + 24,
    *((hwl::MetricsMonitor **)this + 1));
  hwl::MetricsMonitor::addProfileMetric(v221, v222);
  v223 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v224 = (_anonymous_namespace_::GlobalImageCompressedDataReadBW *)operator new(
      0x158uLL);
  v225 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v226 = v224;
  `anonymous
      namespace'::GlobalImageCompressedDataReadBW::GlobalImageCompressedDataReadBW(v224, v164 + 25, v225); hwl:: MetricsMonitor::
          addProfileMetric(v223, v226);
  return 1LL;
}