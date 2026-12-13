__int64 __fastcall hwl::A7v::defineMetrics(hwl::A7v *this) {
  int v1;                        // w3
  core::PerformanceMonitor **v3; // x0
  __int64 v4;                    // x21
  __int64 Block;                 // x0
  __int64 v6;                    // x21
  __int64 v7;                    // x0
  hwl::MetricsMonitor *v8;       // x21
  hwl::Label *v9;                // x19
  hwl::MetricsMonitor *v10;      // x23
  hwl::Metric *v11;              // x22
  __int64 v12;                   // x21
  hwl::MetricsMonitor *v13;      // x23
  hwl::Metric *v14;              // x22
  __int64 v15;                   // x24
  hwl::MetricsMonitor *v16;      // x23
  hwl::Metric *v17;              // x22
  int v18;                       // w2
  int v19;                       // w3
  int v20;                       // w4
  int v21;                       // w5
  int v22;                       // w6
  int v23;                       // w7
  hwl::MetricsMonitor *v24;      // x23
  hwl::Metric *v25;              // x22
  __int64 v26;                   // x24
  hwl::MetricsMonitor *v27;      // x23
  hwl::Metric *v28;              // x22
  int v29;                       // w2
  int v30;                       // w3
  int v31;                       // w4
  int v32;                       // w5
  int v33;                       // w6
  int v34;                       // w7
  hwl::MetricsMonitor *v35;      // x23
  hwl::Label *v36;               // x22
  hwl::MetricsMonitor *v37;      // x23
  hwl::Metric *v38;              // x22
  __int64 v39;                   // x24
  hwl::MetricsMonitor *v40;      // x24
  hwl::Metric *v41;              // x23
  __int64 v42;                   // x22
  hwl::MetricsMonitor *v43;      // x26
  hwl::Metric *v44;              // x24
  __int64 v45;                   // x23
  hwl::MetricsMonitor *v46;      // x27
  hwl::Metric *v47;              // x24
  __int64 v48;                   // x26
  hwl::MetricsMonitor *v49;      // x27
  hwl::Metric *v50;              // x26
  __int64 v51;                   // x24
  hwl::MetricsMonitor *v52;      // x27
  hwl::Metric *v53;              // x26
  int v54;                       // w2
  int v55;                       // w3
  int v56;                       // w4
  int v57;                       // w5
  int v58;                       // w6
  int v59;                       // w7
  hwl::MetricsMonitor *v60;      // x27
  hwl::Label *v61;               // x26
  hwl::Metric *v62;              // x26
  __int64 v63;                   // x27
  hwl::Metric *v64;              // x26
  hwl::Metric *v65;              // x26
  hwl::Metric *v66;              // x26
  hwl::Metric *v67;              // x26
  hwl::Metric *v68;              // x26
  hwl::MetricsMonitor *v69;      // x27
  hwl::Label *v70;               // x26
  hwl::MetricsMonitor *v71;      // x27
  hwl::Metric *v72;              // x26
  int v73;                       // w2
  int v74;                       // w3
  int v75;                       // w4
  int v76;                       // w5
  int v77;                       // w6
  int v78;                       // w7
  hwl::Metric *v79;              // x26
  __int64 v80;                   // x27
  hwl::Metric *v81;              // x26
  __int64 v82;                   // x27
  hwl::Metric *v83;              // x26
  __int64 v84;                   // x27
  hwl::MetricsMonitor *v85;      // x27
  hwl::Metric *v86;              // x26
  int v87;                       // w2
  int v88;                       // w3
  int v89;                       // w4
  int v90;                       // w5
  int v91;                       // w6
  int v92;                       // w7
  hwl::MetricsMonitor *v93;      // x27
  hwl::Metric *v94;              // x26
  int v95;                       // w2
  int v96;                       // w3
  int v97;                       // w4
  int v98;                       // w5
  int v99;                       // w6
  int v100;                      // w7
  hwl::Metric *v101;             // x26
  __int64 v102;                  // x27
  hwl::Metric *v103;             // x26
  __int64 v104;                  // x27
  hwl::Metric *v105;             // x26
  __int64 v106;                  // x27
  hwl::Metric *v107;             // x26
  __int64 v108;                  // x27
  hwl::Metric *v109;             // x26
  __int64 v110;                  // x27
  hwl::MetricsMonitor *v111;     // x27
  hwl::Metric *v112;             // x26
  int v113;                      // w2
  int v114;                      // w3
  int v115;                      // w4
  int v116;                      // w5
  int v117;                      // w6
  int v118;                      // w7
  hwl::Metric *v119;             // x26
  __int64 v120;                  // x27
  hwl::MetricsMonitor *v121;     // x27
  hwl::Metric *v122;             // x26
  int v123;                      // w2
  int v124;                      // w3
  int v125;                      // w4
  int v126;                      // w5
  int v127;                      // w6
  int v128;                      // w7
  hwl::Metric *v129;             // x26
  __int64 v130;                  // x27
  hwl::Metric *v131;             // x26
  __int64 v132;                  // x27
  hwl::Metric *v133;             // x26
  __int64 v134;                  // x27
  hwl::MetricsMonitor *v135;     // x27
  hwl::Metric *v136;             // x26
  int v137;                      // w2
  int v138;                      // w3
  int v139;                      // w4
  int v140;                      // w5
  int v141;                      // w6
  int v142;                      // w7
  hwl::MetricsMonitor *v143;     // x27
  hwl::Metric *v144;             // x26
  int v145;                      // w2
  int v146;                      // w3
  int v147;                      // w4
  int v148;                      // w5
  int v149;                      // w6
  int v150;                      // w7
  hwl::MetricsMonitor *v151;     // x27
  hwl::Metric *v152;             // x26
  int v153;                      // w2
  int v154;                      // w3
  int v155;                      // w4
  int v156;                      // w5
  int v157;                      // w6
  int v158;                      // w7
  hwl::MetricsMonitor *v159;     // x27
  hwl::Metric *v160;             // x26
  int v161;                      // w2
  int v162;                      // w3
  int v163;                      // w4
  int v164;                      // w5
  int v165;                      // w6
  int v166;                      // w7
  hwl::Metric *v167;             // x26
  __int64 v168;                  // x27
  hwl::Metric *v169;             // x26
  __int64 v170;                  // x27
  hwl::MetricsMonitor *v171;     // x27
  hwl::Metric *v172;             // x22
  __int64 v173;                  // x26
  hwl::MetricsMonitor *v174;     // x27
  hwl::Metric *v175;             // x22
  __int64 v176;                  // x26
  hwl::MetricsMonitor *v177;     // x27
  hwl::Metric *v178;             // x22
  __int64 v179;                  // x26
  hwl::MetricsMonitor *v180;     // x27
  hwl::Metric *v181;             // x22
  __int64 v182;                  // x26
  hwl::MetricsMonitor *v183;     // x27
  hwl::Metric *v184;             // x22
  __int64 v185;                  // x26
  hwl::MetricsMonitor *v186;     // x23
  hwl::Label *v187;              // x22
  hwl::MetricsMonitor *v188;     // x26
  hwl::Metric *v189;             // x22
  __int64 v190;                  // x23
  hwl::MetricsMonitor *v191;     // x27
  hwl::Metric *v192;             // x22
  __int64 v193;                  // x26
  hwl::MetricsMonitor *v194;     // x23
  hwl::Metric *v195;             // x22
  __int64 v196;                  // x26
  hwl::MetricsMonitor *v197;     // x23
  hwl::Metric *v198;             // x22
  __int64 v199;                  // x26
  hwl::MetricsMonitor *v200;     // x23
  hwl::Metric *v201;             // x22
  __int64 v202;                  // x26
  hwl::MetricsMonitor *v203;     // x23
  hwl::Metric *v204;             // x22
  __int64 v205;                  // x26
  hwl::MetricsMonitor *v206;     // x23
  hwl::Metric *v207;             // x22
  __int64 v208;                  // x26
  hwl::MetricsMonitor *v209;     // x23
  hwl::Metric *v210;             // x22
  __int64 v211;                  // x26
  hwl::MetricsMonitor *v212;     // x23
  hwl::Metric *v213;             // x22
  __int64 v214;                  // x25
  hwl::MetricsMonitor *v215;     // x23
  hwl::Metric *v216;             // x22
  __int64 v217;                  // x25
  hwl::MetricsMonitor *v218;     // x23
  hwl::Label *v219;              // x22
  hwl::MetricsMonitor *v220;     // x23
  hwl::Metric *v221;             // x22
  __int64 v222;                  // x24
  hwl::MetricsMonitor *v223;     // x21
  hwl::Metric *v224;             // x19
  int v225;                      // w2
  int v226;                      // w3
  int v227;                      // w4
  int v228;                      // w5
  int v229;                      // w6
  int v230;                      // w7
  hwl::MetricsMonitor *v231;     // x21
  hwl::Metric *v232;             // x19
  int v233;                      // w2
  int v234;                      // w3
  int v235;                      // w4
  int v236;                      // w5
  int v237;                      // w6
  int v238;                      // w7
  hwl::MetricsMonitor *v239;     // x21
  hwl::Metric *v240;             // x19
  int v241;                      // w2
  int v242;                      // w3
  int v243;                      // w4
  int v244;                      // w5
  int v245;                      // w6
  int v246;                      // w7
  int v248;                      // [xsp+0h] [xbp+0h]
  int v249;                      // [xsp+0h] [xbp+0h]
  int v250;                      // [xsp+0h] [xbp+0h]
  int v251;                      // [xsp+0h] [xbp+0h]
  int v252;                      // [xsp+0h] [xbp+0h]
  int v253;                      // [xsp+0h] [xbp+0h]
  int v254;                      // [xsp+0h] [xbp+0h]
  int v255;                      // [xsp+0h] [xbp+0h]
  int v256;                      // [xsp+0h] [xbp+0h]
  int v257;                      // [xsp+0h] [xbp+0h]
  int v258;                      // [xsp+0h] [xbp+0h]
  int v259;                      // [xsp+0h] [xbp+0h]
  int v260;                      // [xsp+0h] [xbp+0h]
  int v261;                      // [xsp+0h] [xbp+0h]
  int v262;                      // [xsp+0h] [xbp+0h]
  int v263;                      // [xsp+8h] [xbp+8h]
  int v264;                      // [xsp+8h] [xbp+8h]
  int v265;                      // [xsp+8h] [xbp+8h]
  int v266;                      // [xsp+8h] [xbp+8h]
  int v267;                      // [xsp+8h] [xbp+8h]
  int v268;                      // [xsp+8h] [xbp+8h]
  int v269;                      // [xsp+8h] [xbp+8h]
  int v270;                      // [xsp+8h] [xbp+8h]
  int v271;                      // [xsp+8h] [xbp+8h]
  int v272;                      // [xsp+8h] [xbp+8h]
  int v273;                      // [xsp+8h] [xbp+8h]
  int v274;                      // [xsp+8h] [xbp+8h]
  int v275;                      // [xsp+8h] [xbp+8h]
  int v276;                      // [xsp+8h] [xbp+8h]
  int v277;                      // [xsp+8h] [xbp+8h]
  int v278;                      // [xsp+10h] [xbp+10h]
  int v279;                      // [xsp+10h] [xbp+10h]
  int v280;                      // [xsp+10h] [xbp+10h]
  int v281;                      // [xsp+10h] [xbp+10h]
  int v282;                      // [xsp+10h] [xbp+10h]
  int v283;                      // [xsp+10h] [xbp+10h]
  int v284;                      // [xsp+10h] [xbp+10h]
  int v285;                      // [xsp+10h] [xbp+10h]
  int v286;                      // [xsp+10h] [xbp+10h]
  int v287;                      // [xsp+10h] [xbp+10h]
  int v288;                      // [xsp+10h] [xbp+10h]
  int v289;                      // [xsp+10h] [xbp+10h]
  int v290;                      // [xsp+10h] [xbp+10h]
  int v291;                      // [xsp+10h] [xbp+10h]
  int v292;                      // [xsp+10h] [xbp+10h]
  int v293;                      // [xsp+18h] [xbp+18h]
  int v294;                      // [xsp+18h] [xbp+18h]
  int v295;                      // [xsp+18h] [xbp+18h]
  int v296;                      // [xsp+18h] [xbp+18h]
  int v297;                      // [xsp+18h] [xbp+18h]
  int v298;                      // [xsp+18h] [xbp+18h]
  int v299;                      // [xsp+18h] [xbp+18h]
  int v300;                      // [xsp+18h] [xbp+18h]
  int v301;                      // [xsp+18h] [xbp+18h]
  int v302;                      // [xsp+18h] [xbp+18h]
  int v303;                      // [xsp+18h] [xbp+18h]
  int v304;                      // [xsp+18h] [xbp+18h]
  int v305;                      // [xsp+18h] [xbp+18h]
  int v306;                      // [xsp+18h] [xbp+18h]
  int v307;                      // [xsp+18h] [xbp+18h]
  int v308;                      // [xsp+20h] [xbp+20h]
  int v309;                      // [xsp+20h] [xbp+20h]
  int v310;                      // [xsp+20h] [xbp+20h]
  int v311;                      // [xsp+20h] [xbp+20h]
  int v312;                      // [xsp+20h] [xbp+20h]
  int v313;                      // [xsp+20h] [xbp+20h]
  int v314;                      // [xsp+20h] [xbp+20h]
  int v315;                      // [xsp+20h] [xbp+20h]
  int v316;                      // [xsp+20h] [xbp+20h]
  int v317;                      // [xsp+20h] [xbp+20h]
  int v318;                      // [xsp+20h] [xbp+20h]
  int v319;                      // [xsp+20h] [xbp+20h]
  int v320;                      // [xsp+20h] [xbp+20h]
  int v321;                      // [xsp+20h] [xbp+20h]
  int v322;                      // [xsp+20h] [xbp+20h]
  int v323;                      // [xsp+28h] [xbp+28h]
  int v324;                      // [xsp+28h] [xbp+28h]
  int v325;                      // [xsp+28h] [xbp+28h]
  int v326;                      // [xsp+28h] [xbp+28h]
  int v327;                      // [xsp+28h] [xbp+28h]
  int v328;                      // [xsp+28h] [xbp+28h]
  int v329;                      // [xsp+28h] [xbp+28h]
  int v330;                      // [xsp+28h] [xbp+28h]
  int v331;                      // [xsp+28h] [xbp+28h]
  int v332;                      // [xsp+28h] [xbp+28h]
  int v333;                      // [xsp+28h] [xbp+28h]
  int v334;                      // [xsp+28h] [xbp+28h]
  int v335;                      // [xsp+28h] [xbp+28h]
  int v336;                      // [xsp+28h] [xbp+28h]
  int v337;                      // [xsp+28h] [xbp+28h]
  int v338;                      // [xsp+30h] [xbp+30h]
  int v339;                      // [xsp+30h] [xbp+30h]
  int v340;                      // [xsp+30h] [xbp+30h]
  int v341;                      // [xsp+30h] [xbp+30h]
  int v342;                      // [xsp+30h] [xbp+30h]
  int v343;                      // [xsp+30h] [xbp+30h]
  int v344;                      // [xsp+30h] [xbp+30h]
  int v345;                      // [xsp+30h] [xbp+30h]
  int v346;                      // [xsp+30h] [xbp+30h]
  int v347;                      // [xsp+30h] [xbp+30h]
  int v348;                      // [xsp+30h] [xbp+30h]
  int v349;                      // [xsp+30h] [xbp+30h]
  int v350;                      // [xsp+30h] [xbp+30h]
  int v351;                      // [xsp+30h] [xbp+30h]
  int v352;                      // [xsp+30h] [xbp+30h]
  int v353;                      // [xsp+38h] [xbp+38h]
  int v354;                      // [xsp+38h] [xbp+38h]
  int v355;                      // [xsp+38h] [xbp+38h]
  int v356;                      // [xsp+38h] [xbp+38h]
  int v357;                      // [xsp+38h] [xbp+38h]
  int v358;                      // [xsp+38h] [xbp+38h]
  int v359;                      // [xsp+38h] [xbp+38h]
  int v360;                      // [xsp+38h] [xbp+38h]
  int v361;                      // [xsp+38h] [xbp+38h]
  int v362;                      // [xsp+38h] [xbp+38h]
  int v363;                      // [xsp+38h] [xbp+38h]
  int v364;                      // [xsp+38h] [xbp+38h]
  int v365;                      // [xsp+38h] [xbp+38h]
  int v366;                      // [xsp+38h] [xbp+38h]
  int v367;                      // [xsp+38h] [xbp+38h]
  void *v368;                    // [xsp+40h] [xbp+40h]
  void *v369;                    // [xsp+40h] [xbp+40h]
  void *v370;                    // [xsp+40h] [xbp+40h]
  void *v371;                    // [xsp+40h] [xbp+40h]
  void *v372;                    // [xsp+40h] [xbp+40h]
  void *v373;                    // [xsp+40h] [xbp+40h]
  void *v374;                    // [xsp+40h] [xbp+40h]
  void *v375;                    // [xsp+40h] [xbp+40h]
  void *v376;                    // [xsp+40h] [xbp+40h]
  void *v377;                    // [xsp+40h] [xbp+40h]
  void *v378;                    // [xsp+40h] [xbp+40h]
  void *v379;                    // [xsp+40h] [xbp+40h]
  void *v380;                    // [xsp+40h] [xbp+40h]
  void *v381;                    // [xsp+40h] [xbp+40h]
  void *v382;                    // [xsp+40h] [xbp+40h]
  hwl::MetricsMonitor *v383;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v384;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v385;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v386;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v387;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v388;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v389;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v390;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v391;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v392;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v393;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v394;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v395;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v396;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v397;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v398;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v399;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v400;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v401;     // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v402;     // [xsp+60h] [xbp+60h]
  __int64 v403;                  // [xsp+68h] [xbp+68h]
  __int64 v404;                  // [xsp+68h] [xbp+68h]
  __int64 v405;                  // [xsp+68h] [xbp+68h]
  __int64 v406;                  // [xsp+68h] [xbp+68h]
  __int64 v407;                  // [xsp+68h] [xbp+68h]
  void *v408[2];                 // [xsp+70h] [xbp+70h] BYREF
  _BYTE v409[16];                // [xsp+80h] [xbp+80h] BYREF

  v1 = *((_DWORD *)this + 4);
  v3 = (core::PerformanceMonitor **)*((_QWORD *)this + 1);
  g_DEVICE_ID = v1;
  if (core::PerformanceMonitor::isBlockValid(*v3, "VBIF")) {
    v4 = **((_QWORD **)this + 1);
    std::string::basic_string(v408, "VBIF");
    Block = core::PerformanceMonitor::getBlock(v4, (__int64)v408);
    std::string::assign(Block + 24, "GBIF");
    if (v408[0] != v409)
      operator delete(v408[0]);
  }
  if (core::PerformanceMonitor::isBlockValid(
          **((core::PerformanceMonitor ***)this + 1), "VBIF_PWR")) {
    v6 = **((_QWORD **)this + 1);
    std::string::basic_string(v408, "VBIF_PWR");
    v7 = core::PerformanceMonitor::getBlock(v6, (__int64)v408);
    std::string::_M_replace(v7 + 24, 0LL, *(_QWORD *)(v7 + 32), "GBIF_PWR",
                            8LL);
    if (v408[0] != v409)
      operator delete(v408[0]);
  }
  v8 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v9 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v9, 0, *((hwl::MetricsMonitor **)this + 1), "GPU General",
                    "Basic GPU metrics.");
  hwl::MetricsMonitor::addProfileMetric(v8, v9);
  v10 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v11 = (hwl::Metric *)operator new(0x128uLL);
  v12 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "CLOCKS_PER_SECOND");
  hwl::Metric::Metric((__int64)v11, 1LL, v12, "Clocks / Second",
                      "Number of GPU clocks per second.", (__int64)v408, 3, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v11 = off_EE8F0;
  hwl::Metric::countableRequired((__int64)v11, "CP", 0LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v10, v11);
  v13 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v14 = (hwl::Metric *)operator new(0x128uLL);
  v15 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_BUSY");
  hwl::Metric::Metric(
      (__int64)v14, 2LL, v15, "% Busy",
      "Percentage utilization of the GPU at the current clock rate.\n"
      "This metric can provide you with a sense of how much time the GPU could "
      "be performing more work but is not.  For a t"
      "ypical game / fullscreen application scenario you would want this value "
      "to be 100%.",
      (__int64)v408, 4, -23);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v14 = off_EE928;
  hwl::Metric::countableRequired((__int64)v14, "RBBM", 6LL, 0);
  hwl::Metric::countableRequired((__int64)v14, "CP", 0LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v13, v14);
  v16 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v17 = (hwl::Metric *)operator new(0x130uLL);
  `anonymous namespace'::GPUPercentUtilization::GPUPercentUtilization(
    (__int64)v17,
    *((_QWORD *)this + 1),
    v18,
    v19,
    v20,
    v21,
    v22,
    v23,
    v248,
    v263,
    v278,
    v293,
    v308,
    v323,
    v338,
    v353,
    v368);
  hwl::MetricsMonitor::addProfileMetric(v16, v17);
  v24 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v25 = (hwl::Metric *)operator new(0x128uLL);
  v26 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_CP_OVERHEAD");
  hwl::Metric::Metric((__int64)v25, 4LL, v26, "% CP Overhead",
                      "Percentage of time that CP is busy and the GPU is idle.",
                      (__int64)v408, 4, -5);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v25 = off_EE960;
  hwl::Metric::countableRequired((__int64)v25, "CP", 0LL, 0);
  hwl::Metric::countableRequired((__int64)v25, "CP", 1LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v24, v25);
  v27 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v28 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::PercentGpuBusBusy::PercentGpuBusBusy(
    v28,
    *((_QWORD *)this + 1),
    v29,
    v30,
    v31,
    v32,
    v33,
    v34,
    v249,
    v264,
    v279,
    v294,
    v309,
    v324,
    v339,
    v354,
    v369);
  hwl::MetricsMonitor::addProfileMetric(v27, v28);
  v35 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v36 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v36, 6, *((hwl::MetricsMonitor **)this + 1), "GPU Stalls",
                    "GPU metrics that measure stalls within the pipeline.");
  hwl::MetricsMonitor::addProfileMetric(v35, v36);
  v37 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v38 = (hwl::Metric *)operator new(0x128uLL);
  v39 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_VERTEX_FETCH_STALL");
  hwl::Metric::Metric(
      (__int64)v38, 7LL, v39, "% Vertex Fetch Stall",
      "Percentage of clock cycles where the GPU cannot make any more requests "
      "for vertex data.\n"
      "A high value for this metric implies the GPU cannot get vertex data "
      "from memory fast enough, and rendering performan"
      "ce may be negatively affected.   ",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v38 = off_EE998;
  hwl::Metric::countableRequired((__int64)v38, "PC", 2LL, 0);
  hwl::Metric::countableRequired((__int64)v38, "RBBM", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v37, v38);
  v40 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v41 = (hwl::Metric *)operator new(0x128uLL);
  v42 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_TEXTURE_FETCH_STALL");
  hwl::Metric::Metric(
      (__int64)v41, 8LL, v42, "% Texture Fetch Stall",
      "Percentage of clock cycles where the shader processors cannot make any "
      "more requests for texture data.\n"
      "A high value for this metric implies the shaders cannot get texture "
      "data from the texture pipe (L1, L2 cache or memo"
      "ry) fast enough, and rendering performance may be negatively affected.",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v41 = off_EE9D0;
  hwl::Metric::countableRequired((__int64)v41, "SP", 4LL, 0);
  hwl::Metric::countableRequired((__int64)v41, "RBBM", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v40, v41);
  v43 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v44 = (hwl::Metric *)operator new(0x128uLL);
  v45 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "L1_TEXTURE_CACHE_MISS_PER_PIXEL");
  hwl::Metric::Metric(
      (__int64)v44, 9LL, v45, "L1 Texture Cache Miss Per Pixel",
      "Average number of Texture L1 cache misses per pixel.\n"
      "Lower values for this metric imply better memory coherency.  If this "
      "value is high, consider using compressed textur"
      "es, reducing texture usage, etc.",
      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v44 = off_EEA08;
  hwl::Metric::countableRequired((__int64)v44, "HLSQ", 19LL, 0);
  hwl::Metric::countableRequired((__int64)v44, "TP", 7LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v43, v44);
  v46 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v47 = (hwl::Metric *)operator new(0x128uLL);
  v48 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_TEXTURE_L1_MISS");
  hwl::Metric::Metric(
      (__int64)v47, 10LL, v48, "% Texture L1 Miss",
      "Number of L1 texture cache misses divided by L1 texture cache "
      "requests.\n"
      "This metric does not consider how many texture requests are made per "
      "time period (like the '% GPU L1 Texture cache m"
      "iss' metric), but is simple miss to request ratio.",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v47 = off_EEA40;
  hwl::Metric::countableRequired((__int64)v47, "TP", 7LL, 0);
  hwl::Metric::countableRequired((__int64)v47, "TP", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v46, v47);
  v49 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v50 = (hwl::Metric *)operator new(0x128uLL);
  v51 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_TEXTURE_L2_MISS");
  hwl::Metric::Metric(
      (__int64)v50, 11LL, v51, "% Texture L2 Miss",
      "Number of L2 texture cache misses divided by L2 texture cache "
      "requests.\n"
      "This metric does not consider how many texture requests are made per "
      "time period, but is simple miss to request ratio.",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v50 = off_EEA78;
  hwl::Metric::countableRequired((__int64)v50, "MHUB", 12LL, 0);
  hwl::Metric::countableRequired((__int64)v50, "GLC", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v49, v50);
  v52 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v53 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::PercentStalledonSystemMemory::PercentStalledonSystemMemory(
    v53,
    *((_QWORD *)this + 1),
    v54,
    v55,
    v56,
    v57,
    v58,
    v59,
    v250,
    v265,
    v280,
    v295,
    v310,
    v325,
    v340,
    v355,
    v370);
  hwl::MetricsMonitor::addProfileMetric(v52, v53);
  v60 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v61 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v61, 13, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Primitive Processing",
                    "Metrics relating to primitive counts, rejection, etc.");
  hwl::MetricsMonitor::addProfileMetric(v60, v61);
  v383 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v62 = (hwl::Metric *)operator new(0x128uLL);
  v63 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PRE_CLIPPED_POLYGONS_PER_SECOND");
  hwl::Metric::Metric((__int64)v62, 14LL, v63, "Pre-clipped Polygons/Second",
                      "Number of polygons submitted to the GPU, per second, "
                      "before any hardware clipping.",
                      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v62 = off_EEAB0;
  hwl::Metric::countableRequired((__int64)v62, "TSE", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v383, v62);
  v384 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v64 = (hwl::Metric *)operator new(0x128uLL);
  v403 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_PRIMS_TRIVIALLY_REJECTED");
  hwl::Metric::Metric(
      (__int64)v64, 15LL, v403, "% Prims Trivially Rejected",
      "Percentage of primitives that are trivially rejected.\n"
      "A primitive can be trivially rejected if it is outside the visible "
      "region of the render surface.  These primitives a"
      "re ignored by the rasterizer.",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v64 = off_EEAE8;
  hwl::Metric::countableRequired((__int64)v64, "TSE", 8LL, 0);
  hwl::Metric::countableRequired((__int64)v64, "TSE", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v384, v64);
  v385 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v65 = (hwl::Metric *)operator new(0x128uLL);
  v404 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_PRIMS_CLIPPED");
  hwl::Metric::Metric(
      (__int64)v65, 16LL, v404, "% Prims Clipped",
      "Percentage of primitives clipped by the GPU (where new primitives are "
      "generated).\n"
      "For a primitive to be clipped, it has to have a visible portion inside "
      "the viewport but extend outside the 'guardban"
      "d' - an area that surrounds the viewport and significantly reduces the "
      "number of primitives the hardware has to clip.",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v65 = off_EEB20;
  hwl::Metric::countableRequired((__int64)v65, "TSE", 9LL, 0);
  hwl::Metric::countableRequired((__int64)v65, "TSE", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v385, v65);
  v386 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v66 = (hwl::Metric *)operator new(0x128uLL);
  v405 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "AVERAGE_VERTICES_PER_POLYGON");
  hwl::Metric::Metric(
      (__int64)v66, 17LL, v405, "Average Vertices / Polygon",
      "Average number of vertices per polygon.\nThis will be around 3 for "
      "triangles, and close to 1 for triangle strips.",
      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v66 = off_EEB58;
  hwl::Metric::countableRequired((__int64)v66, "PC", 26LL, 0);
  hwl::Metric::countableRequired((__int64)v66, "TSE", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v386, v66);
  v387 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v67 = (hwl::Metric *)operator new(0x128uLL);
  v406 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "REUSED_VERTICES_PER_SECOND");
  hwl::Metric::Metric(
      (__int64)v67, 18LL, v406, "Reused Vertices / Second",
      "Number of vertices used from the post-transform vertex buffer cache.\n"
      "A vertex may be used in multiple primitives; a high value for this "
      "metric (compared to number of vertices shaded) in"
      "dicates good re-use of transformed vertices, reducing vertex shader "
      "workload.",
      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v67 = off_EEB90;
  hwl::Metric::countableRequired((__int64)v67, "PC", 20LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v387, v67);
  v388 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v68 = (hwl::Metric *)operator new(0x128uLL);
  v407 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "AVERAGE_POLYGON_AREA");
  hwl::Metric::Metric(
      (__int64)v68, 19LL, v407, "Average Polygon Area",
      "Average number of pixels per polygon.\n"
      "Adreno's binning architecture will count a primitive for each 'bin' it "
      "covers, so this metric may not exactly match expectations.",
      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v68 = off_EEBC8;
  hwl::Metric::countableRequired((__int64)v68, "HLSQ", 19LL, 0);
  hwl::Metric::countableRequired((__int64)v68, "TSE", 14LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v388, v68);
  v69 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v70 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v70, 20, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Shader Processing",
                    "Metrics related to GPU shader processing.");
  hwl::MetricsMonitor::addProfileMetric(v69, v70);
  v71 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v72 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::PercentShadersBusy::PercentShadersBusy(
    v72,
    *((_QWORD *)this + 1),
    v73,
    v74,
    v75,
    v76,
    v77,
    v78,
    v251,
    v266,
    v281,
    v296,
    v311,
    v326,
    v341,
    v356,
    v371);
  hwl::MetricsMonitor::addProfileMetric(v71, v72);
  v389 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v79 = (hwl::Metric *)operator new(0x128uLL);
  v80 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_SHADERS_STALLED");
  hwl::Metric::Metric((__int64)v79, 22LL, v80, "% Shaders Stalled",
                      "Percentage of time that all shader cores are idle with "
                      "at least one active wave.",
                      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v79 = off_EEC00;
  hwl::Metric::countableRequired((__int64)v79, "SP", 7LL, 0);
  hwl::Metric::countableRequired((__int64)v79, "RBBM", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v389, v79);
  v390 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v81 = (hwl::Metric *)operator new(0x128uLL);
  v82 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "VERTICES_SHADED_PER_SECOND");
  hwl::Metric::Metric(
      (__int64)v81, 23LL, v82, "Vertices Shaded / Second",
      "Number of vertices submitted to the shader engine, per second.",
      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v81 = off_EEC38;
  hwl::Metric::countableRequired((__int64)v81, "PC", 26LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v390, v81);
  v391 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v83 = (hwl::Metric *)operator new(0x128uLL);
  v84 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "FRAGMENTS_SHADED_PER_SECOND");
  hwl::Metric::Metric(
      (__int64)v83, 24LL, v84, "Fragments Shaded / Second",
      "Number of fragments submitted to the shader engine, per second.",
      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v83 = off_EEC70;
  hwl::Metric::countableRequired((__int64)v83, "HLSQ", 19LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v391, v83);
  v85 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v86 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::VertexInstructionsPerSecond::VertexInstructionsPerSecond(
    v86,
    *((_QWORD *)this + 1),
    v87,
    v88,
    v89,
    v90,
    v91,
    v92,
    v252,
    v267,
    v282,
    v297,
    v312,
    v327,
    v342,
    v357,
    v372);
  hwl::MetricsMonitor::addProfileMetric(v85, v86);
  v93 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v94 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::FragmentInstructionsPerSecond::FragmentInstructionsPerSecond(
    v94,
    *((_QWORD *)this + 1),
    v95,
    v96,
    v97,
    v98,
    v99,
    v100,
    v253,
    v268,
    v283,
    v298,
    v313,
    v328,
    v343,
    v358,
    v373);
  hwl::MetricsMonitor::addProfileMetric(v93, v94);
  v392 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v101 = (hwl::Metric *)operator new(0x128uLL);
  v102 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "FRAGMENT_ALU_INSTRUCTIONS_PER_SEC_FULL");
  hwl::Metric::Metric((__int64)v101, 27LL, v102,
                      "Fragment ALU Instructions / Sec (Full)",
                      "Total number of full precision fragment shader "
                      "instructions issued, per second.\n"
                      "Does not include medium precision instructions or "
                      "texture fetch instructions.",
                      (__int64)v408, 3, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v101 = off_EECA8;
  hwl::Metric::countableRequired((__int64)v101, "SP", 40LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v392, v101);
  v393 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v103 = (hwl::Metric *)operator new(0x128uLL);
  v104 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "FRAGMENT_ALU_INSTRUCTIONS_PER_SEC_HALF");
  hwl::Metric::Metric((__int64)v103, 28LL, v104,
                      "Fragment ALU Instructions / Sec (Half)",
                      "Total number of half precision Scalar fragment shader "
                      "instructions issued, per second.\n"
                      "Does not include full precision instructions or texture "
                      "fetch instructions.",
                      (__int64)v408, 3, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v103 = off_EECE0;
  hwl::Metric::countableRequired((__int64)v103, "SP", 41LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v393, v103);
  v394 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v105 = (hwl::Metric *)operator new(0x128uLL);
  v106 = *((_QWORD *)this + 1);
  std::string::basic_string(v408,
                            "FRAGMENT_INTERPOLATION_INSTRUCTIONS_PER_SECOND");
  hwl::Metric::Metric((__int64)v105, 29LL, v106,
                      "Fragment Interpolation Instructions / Second",
                      "Total number of Scalar fragment shader Interpolation "
                      "instructions issued, per second.",
                      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v105 = off_EED18;
  hwl::Metric::countableRequired((__int64)v105, "SP", 42LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v394, v105);
  v395 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v107 = (hwl::Metric *)operator new(0x128uLL);
  v108 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "FRAGMENT_EFU_INSTRUCTIONS_PER_SECOND");
  hwl::Metric::Metric((__int64)v107, 30LL, v108,
                      "Fragment EFU Instructions / Second",
                      "Total number of Scalar fragment shader Elementary "
                      "Function Unit (EFU) instructions issued, per second.\n"
                      "These include math functions like sin, cos, pow, etc.",
                      (__int64)v408, 3, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v107 = off_EED50;
  hwl::Metric::countableRequired((__int64)v107, "SP", 39LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v395, v107);
  v396 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v109 = (hwl::Metric *)operator new(0x128uLL);
  v110 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "TEXTURES_PER_VERTEX");
  hwl::Metric::Metric((__int64)v109, 31LL, v110, "Textures / Vertex",
                      "Average number of textures referenced per vertex.",
                      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v109 = off_EED88;
  hwl::Metric::countableRequired((__int64)v109, "PC", 26LL, 0);
  hwl::Metric::countableRequired((__int64)v109, "SP", 33LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v396, v109);
  v111 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v112 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::TexturesPerFragment::TexturesPerFragment(
    v112,
    *((_QWORD *)this + 1),
    v113,
    v114,
    v115,
    v116,
    v117,
    v118,
    v254,
    v269,
    v284,
    v299,
    v314,
    v329,
    v344,
    v359,
    v374);
  hwl::MetricsMonitor::addProfileMetric(v111, v112);
  v397 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v119 = (hwl::Metric *)operator new(0x128uLL);
  v120 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "ALU_PER_VERTEX");
  hwl::Metric::Metric((__int64)v119, 33LL, v120, "ALU / Vertex",
                      "Average number of vertex scalar shader ALU instructions "
                      "issued per shaded vertex.\n"
                      "Does not include fragment shader instructions.",
                      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v119 = off_EEDC0;
  hwl::Metric::countableRequired((__int64)v119, "PC", 26LL, 0);
  hwl::Metric::countableRequired((__int64)v119, "SP", 35LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v397, v119);
  v121 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v122 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::ALUPerFragment::ALUPerFragment(
    v122,
    *((_QWORD *)this + 1),
    v123,
    v124,
    v125,
    v126,
    v127,
    v128,
    v255,
    v270,
    v285,
    v300,
    v315,
    v330,
    v345,
    v360,
    v375);
  hwl::MetricsMonitor::addProfileMetric(v121, v122);
  v398 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v129 = (hwl::Metric *)operator new(0x128uLL);
  v130 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "EFU_PER_FRAGMENT");
  hwl::Metric::Metric((__int64)v129, 35LL, v130, "EFU / Fragment",
                      "Average number of scalar fragment shader EFU "
                      "instructions issued per shaded fragment.\n"
                      "Does not include Vertex EFU instructions",
                      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v129 = off_EEDF8;
  hwl::Metric::countableRequired((__int64)v129, "SP", 39LL, 0);
  hwl::Metric::countableRequired((__int64)v129, "HLSQ", 8LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v398, v129);
  v399 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v131 = (hwl::Metric *)operator new(0x128uLL);
  v132 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "EFU_PER_VERTEX");
  hwl::Metric::Metric((__int64)v131, 36LL, v132, "EFU / Vertex",
                      "Average number of scalar vertex shader EFU instructions "
                      "issued per shaded vertex.\n"
                      "Does not include fragment EFU instructions",
                      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v131 = off_EEE30;
  hwl::Metric::countableRequired((__int64)v131, "PC", 26LL, 0);
  hwl::Metric::countableRequired((__int64)v131, "SP", 34LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v399, v131);
  v400 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v133 = (hwl::Metric *)operator new(0x128uLL);
  v134 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "INTERPOLATION_INSTRUCTIONS_PER_FRAGMENT");
  hwl::Metric::Metric((__int64)v133, 37LL, v134,
                      "Interpolation Instructions / Fragment",
                      "Average number of barycentric interpolation scalar "
                      "instructions issued per shaded fragment.",
                      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v133 = off_EEE68;
  hwl::Metric::countableRequired((__int64)v133, "SP", 42LL, 0);
  hwl::Metric::countableRequired((__int64)v133, "HLSQ", 8LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v400, v133);
  v135 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v136 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::PercentTimeShadingFragments::PercentTimeShadingFragments(
    v136,
    *((_QWORD *)this + 1),
    v137,
    v138,
    v139,
    v140,
    v141,
    v142,
    v256,
    v271,
    v286,
    v301,
    v316,
    v331,
    v346,
    v361,
    v376);
  hwl::MetricsMonitor::addProfileMetric(v135, v136);
  v143 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v144 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::PercentTimeShadingVertices::PercentTimeShadingVertices(
    v144,
    *((_QWORD *)this + 1),
    v145,
    v146,
    v147,
    v148,
    v149,
    v150,
    v257,
    v272,
    v287,
    v302,
    v317,
    v332,
    v347,
    v362,
    v377);
  hwl::MetricsMonitor::addProfileMetric(v143, v144);
  v151 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v152 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::PercentTimeCompute::PercentTimeCompute(
    v152,
    *((_QWORD *)this + 1),
    v153,
    v154,
    v155,
    v156,
    v157,
    v158,
    v258,
    v273,
    v288,
    v303,
    v318,
    v333,
    v348,
    v363,
    v378);
  hwl::MetricsMonitor::addProfileMetric(v151, v152);
  v159 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v160 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::PercentShaderALUCapacityUtilized::PercentShaderALUCapacityUtilized(
    v160,
    *((_QWORD *)this + 1),
    v161,
    v162,
    v163,
    v164,
    v165,
    v166,
    v259,
    v274,
    v289,
    v304,
    v319,
    v334,
    v349,
    v364,
    v379);
  hwl::MetricsMonitor::addProfileMetric(v159, v160);
  v401 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v167 = (hwl::Metric *)operator new(0x128uLL);
  v168 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_TIME_ALUS_WORKING");
  hwl::Metric::Metric(
      (__int64)v167, 42LL, v168, "% Time ALUs Working",
      "Percentage of time the ALUs are working while the Shaders are busy.",
      (__int64)v408, 4, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v167 = off_EEEA0;
  hwl::Metric::countableRequired((__int64)v167, "SP", 0LL, 0);
  hwl::Metric::countableRequired((__int64)v167, "SP", 1LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v401, v167);
  v402 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v169 = (hwl::Metric *)operator new(0x128uLL);
  v170 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_TIME_EFUS_WORKING");
  hwl::Metric::Metric(
      (__int64)v169, 43LL, v170, "% Time EFUs Working",
      "Percentage of time the EFUs are working while the Shaders are busy.",
      (__int64)v408, 4, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v169 = off_EEED8;
  hwl::Metric::countableRequired((__int64)v169, "SP", 0LL, 0);
  hwl::Metric::countableRequired((__int64)v169, "SP", 2LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v402, v169);
  v171 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v172 = (hwl::Metric *)operator new(0x128uLL);
  v173 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_NEAREST_FILTERED");
  hwl::Metric::Metric(
      (__int64)v172, 44LL, v173, "% Nearest Filtered",
      "Percent of texels filtered using the 'Nearest' sampling method.",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v172 = off_EEF10;
  hwl::Metric::countableRequired((__int64)v172, "TP", 25LL, 0);
  hwl::Metric::countableRequired((__int64)v172, "TP", 10LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v171, v172);
  v174 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v175 = (hwl::Metric *)operator new(0x128uLL);
  v176 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_LINEAR_FILTERED");
  hwl::Metric::Metric(
      (__int64)v175, 45LL, v176, "% Linear Filtered",
      "Percent of texels filtered using the 'Linear' sampling method.",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v175 = off_EEF48;
  hwl::Metric::countableRequired((__int64)v175, "TP", 10LL, 0);
  hwl::Metric::countableRequired((__int64)v175, "TP", 26LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v174, v175);
  v177 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v178 = (hwl::Metric *)operator new(0x128uLL);
  v179 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_ANISOTROPIC_FILTERED");
  hwl::Metric::Metric(
      (__int64)v178, 46LL, v179, "% Anisotropic Filtered",
      "Percent of texels filtered using the 'Anisotropic' sampling method.",
      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v178 = off_EEF80;
  hwl::Metric::countableRequired((__int64)v178, "TP", 10LL, 0);
  hwl::Metric::countableRequired((__int64)v178, "TP", 28LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v177, v178);
  v180 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v181 = (hwl::Metric *)operator new(0x128uLL);
  v182 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_NON_BASE_LEVEL_TEXTURES");
  hwl::Metric::Metric((__int64)v181, 47LL, v182, "% Non-Base Level Textures",
                      "Percent of texels coming from a non-base MIP level.",
                      (__int64)v408, 4, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v181 = off_EEFB8;
  hwl::Metric::countableRequired((__int64)v181, "TP", 10LL, 0);
  hwl::Metric::countableRequired((__int64)v181, "TP", 29LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v180, v181);
  v183 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v184 = (hwl::Metric *)operator new(0x128uLL);
  v185 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PERCENT_TEXTURE_PIPES_BUSY");
  hwl::Metric::Metric((__int64)v184, 48LL, v185, "% Texture Pipes Busy",
                      "Percentage of time that any texture pipe is busy.",
                      (__int64)v408, 4, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v184 = off_EEFF0;
  hwl::Metric::countableRequired((__int64)v184, "TP", 0LL, 0);
  hwl::Metric::countableRequired((__int64)v184, "RBBM", 6LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v183, v184);
  v186 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v187 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v187, 49, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Memory Stats", "GPU memory access related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v186, v187);
  v188 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v189 = (hwl::Metric *)operator new(0x128uLL);
  v190 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "READ_TOTAL");
  hwl::Metric::Metric(
      (__int64)v189, 50LL, v190, "Read Total (Bytes/sec)",
      "Total number of bytes read by the GPU from memory, per second.",
      (__int64)v408, 3, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v189 = off_EF028;
  hwl::Metric::countableRequired((__int64)v189, "GBIF", 34LL, 0);
  hwl::Metric::countableRequired((__int64)v189, "GBIF", 35LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v188, v189);
  v191 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v192 = (hwl::Metric *)operator new(0x128uLL);
  v193 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "WRITE_TOTAL");
  hwl::Metric::Metric(
      (__int64)v192, 51LL, v193, "Write Total (Bytes/sec)",
      "Total number of bytes written by the GPU to memory, per second.",
      (__int64)v408, 3, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v192 = off_EF060;
  hwl::Metric::countableRequired((__int64)v192, "GBIF", 46LL, 0);
  hwl::Metric::countableRequired((__int64)v192, "GBIF", 47LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v191, v192);
  v194 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v195 = (hwl::Metric *)operator new(0x128uLL);
  v196 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "TEXTURE_MEMORY_READ_BW");
  hwl::Metric::Metric(
      (__int64)v195, 52LL, v196, "Texture Memory Read BW (Bytes/Second)",
      "Bytes of texture data read from memory per second.\n"
      "Includes bytes of platform compressed texture data read from memory.",
      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v195 = off_EF098;
  hwl::Metric::countableRequired((__int64)v195, "MHUB", 12LL, 0);
  hwl::Metric::countableRequired((__int64)v195, "MHUB", 5LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v194, v195);
  v197 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v198 = (hwl::Metric *)operator new(0x128uLL);
  v199 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "UBWC_TEXTURE_MEMORY_READ_BW");
  hwl::Metric::Metric(
      (__int64)v198, 53LL, v199, "UBWC Texture Memory Read BW (Bytes/Second)",
      "Bytes of UBWC compressed texture data read from memory per second.",
      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v198 = off_EF0D0;
  hwl::Metric::countableRequired((__int64)v198, "MHUB", 5LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v197, v198);
  v200 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v201 = (hwl::Metric *)operator new(0x128uLL);
  v202 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "VERTEX_MEMORY_READ");
  hwl::Metric::Metric((__int64)v201, 54LL, v202,
                      "Vertex Memory Read (Bytes/Second)",
                      "Bytes of vertex data read from memory per second.",
                      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v201 = off_EF108;
  hwl::Metric::countableRequired((__int64)v201, "MHUB", 13LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v200, v201);
  v203 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v204 = (hwl::Metric *)operator new(0x128uLL);
  v205 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "SP_MEMORY_READ");
  hwl::Metric::Metric(
      (__int64)v204, 55LL, v205, "SP Memory Read (Bytes/Second)",
      "Bytes of data read from memory by the Shader Processors, per second.",
      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v204 = off_EF140;
  hwl::Metric::countableRequired((__int64)v204, "MHUB", 16LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v203, v204);
  v206 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v207 = (hwl::Metric *)operator new(0x128uLL);
  v208 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "AVG_BYTES_PER_FRAGMENT");
  hwl::Metric::Metric(
      (__int64)v207, 56LL, v208, "Avg Bytes / Fragment",
      "Average number of bytes transferred from main memory for each fragment.",
      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v207 = off_EF178;
  hwl::Metric::countableRequired((__int64)v207, "MHUB", 12LL, 0);
  hwl::Metric::countableRequired((__int64)v207, "HLSQ", 19LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v206, v207);
  v209 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v210 = (hwl::Metric *)operator new(0x128uLL);
  v211 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "AVG_BYTES_PER_VERTEX");
  hwl::Metric::Metric(
      (__int64)v210, 57LL, v211, "Avg Bytes / Vertex",
      "Average number of bytes transferred from main memory for each vertex.",
      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v210 = off_EF1B0;
  hwl::Metric::countableRequired((__int64)v210, "MHUB", 13LL, 0);
  hwl::Metric::countableRequired((__int64)v210, "PC", 26LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v209, v210);
  v212 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v213 = (hwl::Metric *)operator new(0x128uLL);
  v214 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "VISSTREAM_WRITES");
  hwl::Metric::Metric((__int64)v213, 58LL, v214, "VisStream Writes (Bytes/sec)",
                      "Total number of bytes written by the Visibility Stream "
                      "Compressors to memory, per second.",
                      (__int64)v408, 3, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v213 = off_EF1E8;
  hwl::Metric::countableRequired((__int64)v213, "GLC", 15LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v212, v213);
  v215 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v216 = (hwl::Metric *)operator new(0x128uLL);
  v217 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "AVG_MEMORY_LATENCY_CYCLES");
  hwl::Metric::Metric((__int64)v216, 59LL, v217, "Avg Memory Latency Cycles",
                      "Average number of GPU cycles taken to fetch memory into "
                      "the L2 cache from system memory.",
                      (__int64)v408, 2, -17);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v216 = off_EF220;
  hwl::Metric::countableRequired((__int64)v216, "MHUB", 2LL, 0);
  hwl::Metric::countableRequired((__int64)v216, "MHUB", 3LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v215, v216);
  v218 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v219 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v219, 60, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Preemption", "GPU preemption related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v218, v219);
  v220 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v221 = (hwl::Metric *)operator new(0x128uLL);
  v222 = *((_QWORD *)this + 1);
  std::string::basic_string(v408, "PREEMPTIONS_PER_SECOND");
  hwl::Metric::Metric(
      (__int64)v221, 61LL, v222, "Preemptions / second",
      "The number of GPU preemptions that occurred, per second.", (__int64)v408,
      3, -1);
  if (v408[0] != v409)
    operator delete(v408[0]);
  *(_QWORD *)v221 = off_EF258;
  hwl::Metric::countableRequired((__int64)v221, "CP", 3LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v220, v221);
  v223 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v224 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::AvgPreemptionDelay::AvgPreemptionDelay(
    v224,
    *((_QWORD *)this + 1),
    v225,
    v226,
    v227,
    v228,
    v229,
    v230,
    v260,
    v275,
    v290,
    v305,
    v320,
    v335,
    v350,
    v365,
    v380);
  hwl::MetricsMonitor::addProfileMetric(v223, v224);
  v231 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v232 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::AvgPreemptionSaveTime::AvgPreemptionSaveTime(
    v232,
    *((_QWORD *)this + 1),
    v233,
    v234,
    v235,
    v236,
    v237,
    v238,
    v261,
    v276,
    v291,
    v306,
    v321,
    v336,
    v351,
    v366,
    v381);
  hwl::MetricsMonitor::addProfileMetric(v231, v232);
  v239 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v240 = (hwl::Metric *)operator new(0x128uLL);
  `anonymous namespace'::AvgPreemptionRestoreTime::AvgPreemptionRestoreTime(
    v240,
    *((_QWORD *)this + 1),
    v241,
    v242,
    v243,
    v244,
    v245,
    v246,
    v262,
    v277,
    v292,
    v307,
    v322,
    v337,
    v352,
    v367,
    v382);
  hwl::MetricsMonitor::addProfileMetric(v239, v240);
  return 1LL;
}