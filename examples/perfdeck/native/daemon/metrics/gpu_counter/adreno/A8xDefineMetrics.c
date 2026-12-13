__int64 __fastcall hwl::A8x::defineMetrics(hwl::A8x *this) {
  int v1;                     // w1
  __int64 v3;                 // x0
  hwl::MetricsMonitor *v4;    // x21
  hwl::Label *v5;             // x20
  hwl::MetricsMonitor *v6;    // x21
  hwl::Metric *v7;            // x20
  int v8;                     // w2
  int v9;                     // w3
  int v10;                    // w4
  int v11;                    // w5
  int v12;                    // w6
  int v13;                    // w7
  hwl::MetricsMonitor *v14;   // x25
  A8xMetric *v15;             // x22
  __int64 v16;                // x21
  hwl::MetricsMonitor *v17;   // x25
  A8xMetric *v18;             // x22
  const char *v19;            // x23
  __int64 v20;                // x26
  hwl::MetricsMonitor *v21;   // x23
  hwl::Metric *v22;           // x22
  int v23;                    // w2
  int v24;                    // w3
  int v25;                    // w4
  int v26;                    // w5
  int v27;                    // w6
  int v28;                    // w7
  hwl::MetricsMonitor *v29;   // x25
  A8xMetric *v30;             // x22
  __int64 v31;                // x23
  hwl::MetricsMonitor *v32;   // x25
  A8xMetric *v33;             // x22
  __int64 v34;                // x26
  hwl::MetricsMonitor *v35;   // x25
  hwl::Label *v36;            // x22
  hwl::MetricsMonitor *v37;   // x25
  A8xMetric *v38;             // x22
  __int64 v39;                // x26
  hwl::MetricsMonitor *v40;   // x26
  A8xMetric *v41;             // x25
  __int64 v42;                // x22
  hwl::MetricsMonitor *v43;   // x28
  A8xMetric *v44;             // x25
  __int64 v45;                // x26
  hwl::MetricsMonitor *v46;   // x28
  hwl::Metric *v47;           // x25
  int v48;                    // w2
  int v49;                    // w3
  int v50;                    // w4
  int v51;                    // w5
  int v52;                    // w6
  int v53;                    // w7
  A8xMetric *v54;             // x25
  __int64 v55;                // x28
  A8xMetric *v56;             // x25
  __int64 v57;                // x28
  hwl::MetricsMonitor *v58;   // x28
  hwl::Metric *v59;           // x25
  int v60;                    // w2
  int v61;                    // w3
  int v62;                    // w4
  int v63;                    // w5
  int v64;                    // w6
  int v65;                    // w7
  A8xMetric *v66;             // x25
  __int64 v67;                // x28
  hwl::MetricsMonitor *v68;   // x28
  hwl::Label *v69;            // x25
  hwl::MetricsMonitor *v70;   // x28
  hwl::Metric *v71;           // x25
  int v72;                    // w2
  int v73;                    // w3
  int v74;                    // w4
  int v75;                    // w5
  int v76;                    // w6
  int v77;                    // w7
  A8xMetric *v78;             // x25
  __int64 v79;                // x28
  A8xMetric *v80;             // x25
  A8xMetric *v81;             // x25
  hwl::Metric *v82;           // x25
  int v83;                    // w2
  int v84;                    // w3
  int v85;                    // w4
  int v86;                    // w5
  int v87;                    // w6
  int v88;                    // w7
  A8xMetric *v89;             // x25
  A8xMetric *v90;             // x25
  __int64 v91;                // x28
  A8xMetric *v92;             // x25
  A8xMetric *v93;             // x25
  __int64 v94;                // x28
  hwl::MetricsMonitor *v95;   // x28
  hwl::Label *v96;            // x25
  hwl::MetricsMonitor *v97;   // x28
  hwl::Metric *v98;           // x25
  int v99;                    // w2
  int v100;                   // w3
  int v101;                   // w4
  int v102;                   // w5
  int v103;                   // w6
  int v104;                   // w7
  A8xMetric *v105;            // x25
  __int64 v106;               // x28
  hwl::MetricsMonitor *v107;  // x28
  hwl::Metric *v108;          // x25
  int v109;                   // w2
  int v110;                   // w3
  int v111;                   // w4
  int v112;                   // w5
  int v113;                   // w6
  int v114;                   // w7
  hwl::MetricsMonitor *v115;  // x28
  hwl::Metric *v116;          // x25
  int v117;                   // w2
  int v118;                   // w3
  int v119;                   // w4
  int v120;                   // w5
  int v121;                   // w6
  int v122;                   // w7
  hwl::MetricsMonitor *v123;  // x28
  hwl::Metric *v124;          // x25
  int v125;                   // w2
  int v126;                   // w3
  int v127;                   // w4
  int v128;                   // w5
  int v129;                   // w6
  int v130;                   // w7
  hwl::MetricsMonitor *v131;  // x28
  hwl::Metric *v132;          // x25
  int v133;                   // w2
  int v134;                   // w3
  int v135;                   // w4
  int v136;                   // w5
  int v137;                   // w6
  int v138;                   // w7
  hwl::MetricsMonitor *v139;  // x28
  hwl::Metric *v140;          // x25
  int v141;                   // w2
  int v142;                   // w3
  int v143;                   // w4
  int v144;                   // w5
  int v145;                   // w6
  int v146;                   // w7
  hwl::MetricsMonitor *v147;  // x28
  hwl::Metric *v148;          // x25
  int v149;                   // w2
  int v150;                   // w3
  int v151;                   // w4
  int v152;                   // w5
  int v153;                   // w6
  int v154;                   // w7
  hwl::MetricsMonitor *v155;  // x28
  hwl::Metric *v156;          // x25
  int v157;                   // w2
  int v158;                   // w3
  int v159;                   // w4
  int v160;                   // w5
  int v161;                   // w6
  int v162;                   // w7
  hwl::MetricsMonitor *v163;  // x28
  hwl::Metric *v164;          // x25
  int v165;                   // w2
  int v166;                   // w3
  int v167;                   // w4
  int v168;                   // w5
  int v169;                   // w6
  int v170;                   // w7
  hwl::MetricsMonitor *v171;  // x28
  hwl::Metric *v172;          // x25
  int v173;                   // w2
  int v174;                   // w3
  int v175;                   // w4
  int v176;                   // w5
  int v177;                   // w6
  int v178;                   // w7
  A8xMetric *v179;            // x25
  __int64 v180;               // x28
  hwl::MetricsMonitor *v181;  // x28
  hwl::Metric *v182;          // x25
  int v183;                   // w2
  int v184;                   // w3
  int v185;                   // w4
  int v186;                   // w5
  int v187;                   // w6
  int v188;                   // w7
  A8xMetric *v189;            // x25
  __int64 v190;               // x28
  A8xMetric *v191;            // x25
  __int64 v192;               // x28
  hwl::MetricsMonitor *v193;  // x28
  hwl::Metric *v194;          // x25
  int v195;                   // w2
  int v196;                   // w3
  int v197;                   // w4
  int v198;                   // w5
  int v199;                   // w6
  int v200;                   // w7
  A8xMetric *v201;            // x25
  __int64 v202;               // x28
  hwl::MetricsMonitor *v203;  // x28
  hwl::Metric *v204;          // x25
  int v205;                   // w2
  int v206;                   // w3
  int v207;                   // w4
  int v208;                   // w5
  int v209;                   // w6
  int v210;                   // w7
  hwl::MetricsMonitor *v211;  // x28
  hwl::Metric *v212;          // x25
  int v213;                   // w2
  int v214;                   // w3
  int v215;                   // w4
  int v216;                   // w5
  int v217;                   // w6
  int v218;                   // w7
  hwl::MetricsMonitor *v219;  // x28
  hwl::Metric *v220;          // x25
  int v221;                   // w2
  int v222;                   // w3
  int v223;                   // w4
  int v224;                   // w5
  int v225;                   // w6
  int v226;                   // w7
  hwl::MetricsMonitor *v227;  // x28
  hwl::Metric *v228;          // x25
  int v229;                   // w2
  int v230;                   // w3
  int v231;                   // w4
  int v232;                   // w5
  int v233;                   // w6
  int v234;                   // w7
  A8xMetric *v235;            // x25
  __int64 v236;               // x28
  A8xMetric *v237;            // x25
  __int64 v238;               // x28
  hwl::MetricsMonitor *v239;  // x27
  hwl::Metric *v240;          // x25
  int v241;                   // w2
  int v242;                   // w3
  int v243;                   // w4
  int v244;                   // w5
  int v245;                   // w6
  int v246;                   // w7
  hwl::MetricsMonitor *v247;  // x27
  hwl::Metric *v248;          // x25
  int v249;                   // w2
  int v250;                   // w3
  int v251;                   // w4
  int v252;                   // w5
  int v253;                   // w6
  int v254;                   // w7
  hwl::MetricsMonitor *v255;  // x27
  hwl::Metric *v256;          // x25
  int v257;                   // w2
  int v258;                   // w3
  int v259;                   // w4
  int v260;                   // w5
  int v261;                   // w6
  int v262;                   // w7
  hwl::MetricsMonitor *v263;  // x27
  hwl::Metric *v264;          // x25
  int v265;                   // w2
  int v266;                   // w3
  int v267;                   // w4
  int v268;                   // w5
  int v269;                   // w6
  int v270;                   // w7
  hwl::MetricsMonitor *v271;  // x27
  hwl::Metric *v272;          // x25
  int v273;                   // w2
  int v274;                   // w3
  int v275;                   // w4
  int v276;                   // w5
  int v277;                   // w6
  int v278;                   // w7
  hwl::MetricsMonitor *v279;  // x28
  A8xMetric *v280;            // x25
  __int64 v281;               // x27
  hwl::MetricsMonitor *v282;  // x27
  A8xMetric *v283;            // x24
  __int64 v284;               // x25
  hwl::MetricsMonitor *v285;  // x27
  A8xMetric *v286;            // x24
  __int64 v287;               // x25
  hwl::MetricsMonitor *v288;  // x27
  A8xMetric *v289;            // x24
  __int64 v290;               // x25
  hwl::MetricsMonitor *v291;  // x27
  A8xMetric *v292;            // x24
  __int64 v293;               // x25
  hwl::MetricsMonitor *v294;  // x27
  A8xMetric *v295;            // x24
  __int64 v296;               // x25
  hwl::MetricsMonitor *v297;  // x25
  hwl::Label *v298;           // x24
  hwl::MetricsMonitor *v299;  // x25
  hwl::Metric *v300;          // x24
  int v301;                   // w2
  int v302;                   // w3
  int v303;                   // w4
  int v304;                   // w5
  int v305;                   // w6
  int v306;                   // w7
  hwl::MetricsMonitor *v307;  // x25
  hwl::Metric *v308;          // x24
  int v309;                   // w2
  int v310;                   // w3
  int v311;                   // w4
  int v312;                   // w5
  int v313;                   // w6
  int v314;                   // w7
  hwl::MetricsMonitor *v315;  // x25
  hwl::Metric *v316;          // x24
  int v317;                   // w2
  int v318;                   // w3
  int v319;                   // w4
  int v320;                   // w5
  int v321;                   // w6
  int v322;                   // w7
  hwl::MetricsMonitor *v323;  // x25
  hwl::Metric *v324;          // x24
  int v325;                   // w2
  int v326;                   // w3
  int v327;                   // w4
  int v328;                   // w5
  int v329;                   // w6
  int v330;                   // w7
  hwl::MetricsMonitor *v331;  // x25
  hwl::Metric *v332;          // x24
  int v333;                   // w2
  int v334;                   // w3
  int v335;                   // w4
  int v336;                   // w5
  int v337;                   // w6
  int v338;                   // w7
  hwl::MetricsMonitor *v339;  // x25
  hwl::Metric *v340;          // x24
  int v341;                   // w2
  int v342;                   // w3
  int v343;                   // w4
  int v344;                   // w5
  int v345;                   // w6
  int v346;                   // w7
  hwl::MetricsMonitor *v347;  // x27
  A8xMetric *v348;            // x24
  __int64 v349;               // x25
  hwl::MetricsMonitor *v350;  // x27
  A8xMetric *v351;            // x24
  __int64 v352;               // x25
  hwl::MetricsMonitor *v353;  // x25
  hwl::Metric *v354;          // x24
  int v355;                   // w2
  int v356;                   // w3
  int v357;                   // w4
  int v358;                   // w5
  int v359;                   // w6
  int v360;                   // w7
  hwl::MetricsMonitor *v361;  // x25
  hwl::Metric *v362;          // x24
  int v363;                   // w2
  int v364;                   // w3
  int v365;                   // w4
  int v366;                   // w5
  int v367;                   // w6
  int v368;                   // w7
  hwl::MetricsMonitor *v369;  // x25
  hwl::Label *v370;           // x24
  hwl::MetricsMonitor *v371;  // x25
  hwl::Metric *v372;          // x24
  int v373;                   // w2
  int v374;                   // w3
  int v375;                   // w4
  int v376;                   // w5
  int v377;                   // w6
  int v378;                   // w7
  hwl::MetricsMonitor *v379;  // x25
  hwl::Metric *v380;          // x24
  int v381;                   // w2
  int v382;                   // w3
  int v383;                   // w4
  int v384;                   // w5
  int v385;                   // w6
  int v386;                   // w7
  hwl::MetricsMonitor *v387;  // x25
  hwl::Metric *v388;          // x24
  int v389;                   // w2
  int v390;                   // w3
  int v391;                   // w4
  int v392;                   // w5
  int v393;                   // w6
  int v394;                   // w7
  hwl::MetricsMonitor *v395;  // x25
  hwl::Metric *v396;          // x24
  int v397;                   // w2
  int v398;                   // w3
  int v399;                   // w4
  int v400;                   // w5
  int v401;                   // w6
  int v402;                   // w7
  hwl::MetricsMonitor *v403;  // x25
  hwl::Label *v404;           // x24
  hwl::MetricsMonitor *v405;  // x25
  hwl::Metric *v406;          // x24
  int v407;                   // w2
  int v408;                   // w3
  int v409;                   // w4
  int v410;                   // w5
  int v411;                   // w6
  int v412;                   // w7
  hwl::MetricsMonitor *v413;  // x25
  A8xMetric *v414;            // x24
  __int64 v415;               // x27
  double v416;                // d0
  hwl::MetricsMonitor *v417;  // x25
  A8xMetric *v418;            // x24
  __int64 v419;               // x27
  double v420;                // d0
  hwl::MetricsMonitor *v421;  // x25
  A8xMetric *v422;            // x24
  __int64 v423;               // x21
  hwl::MetricsMonitor *v424;  // x25
  A8xMetric *v425;            // x24
  __int64 v426;               // x27
  hwl::MetricsMonitor *v427;  // x25
  A8xMetric *v428;            // x24
  __int64 v429;               // x27
  hwl::MetricsMonitor *v430;  // x25
  A8xMetric *v431;            // x24
  __int64 v432;               // x27
  hwl::MetricsMonitor *v433;  // x25
  A8xMetric *v434;            // x24
  __int64 v435;               // x27
  hwl::MetricsMonitor *v436;  // x25
  A8xMetric *v437;            // x24
  __int64 v438;               // x27
  hwl::MetricsMonitor *v439;  // x25
  A8xMetric *v440;            // x24
  __int64 v441;               // x27
  hwl::MetricsMonitor *v442;  // x24
  hwl::Metric *v443;          // x22
  int v444;                   // w2
  int v445;                   // w3
  int v446;                   // w4
  int v447;                   // w5
  int v448;                   // w6
  int v449;                   // w7
  hwl::MetricsMonitor *v450;  // x24
  hwl::Metric *v451;          // x22
  int v452;                   // w2
  int v453;                   // w3
  int v454;                   // w4
  int v455;                   // w5
  int v456;                   // w6
  int v457;                   // w7
  hwl::MetricsMonitor *v458;  // x24
  A8xMetric *v459;            // x22
  __int64 v460;               // x25
  hwl::MetricsMonitor *v461;  // x24
  A8xMetric *v462;            // x22
  __int64 v463;               // x25
  hwl::MetricsMonitor *v464;  // x24
  A8xMetric *v465;            // x22
  __int64 v466;               // x25
  hwl::MetricsMonitor *v467;  // x21
  hwl::Metric *v468;          // x20
  int v469;                   // w2
  int v470;                   // w3
  int v471;                   // w4
  int v472;                   // w5
  int v473;                   // w6
  int v474;                   // w7
  hwl::MetricsMonitor *v475;  // x21
  hwl::Metric *v476;          // x20
  int v477;                   // w2
  int v478;                   // w3
  int v479;                   // w4
  int v480;                   // w5
  int v481;                   // w6
  int v482;                   // w7
  hwl::MetricsMonitor *v483;  // x21
  hwl::Metric *v484;          // x20
  int v485;                   // w2
  int v486;                   // w3
  int v487;                   // w4
  int v488;                   // w5
  int v489;                   // w6
  int v490;                   // w7
  hwl::MetricsMonitor *v491;  // x21
  hwl::Metric *v492;          // x20
  int v493;                   // w2
  int v494;                   // w3
  int v495;                   // w4
  int v496;                   // w5
  int v497;                   // w6
  int v498;                   // w7
  hwl::MetricsMonitor *v499;  // x20
  hwl::Metric *v500;          // x0
  __int64 v501;               // x1
  hwl::Metric *v502;          // x19
  int v503;                   // w2
  int v504;                   // w3
  int v505;                   // w4
  int v506;                   // w5
  int v507;                   // w6
  int v508;                   // w7
  __int64 v510;               // x2
  double v511;                // d0
  int v512;                   // [xsp+0h] [xbp+0h]
  int v513;                   // [xsp+0h] [xbp+0h]
  int v514;                   // [xsp+0h] [xbp+0h]
  int v515;                   // [xsp+0h] [xbp+0h]
  int v516;                   // [xsp+0h] [xbp+0h]
  int v517;                   // [xsp+0h] [xbp+0h]
  int v518;                   // [xsp+0h] [xbp+0h]
  int v519;                   // [xsp+0h] [xbp+0h]
  int v520;                   // [xsp+0h] [xbp+0h]
  int v521;                   // [xsp+0h] [xbp+0h]
  int v522;                   // [xsp+0h] [xbp+0h]
  int v523;                   // [xsp+0h] [xbp+0h]
  int v524;                   // [xsp+0h] [xbp+0h]
  int v525;                   // [xsp+0h] [xbp+0h]
  int v526;                   // [xsp+0h] [xbp+0h]
  int v527;                   // [xsp+0h] [xbp+0h]
  int v528;                   // [xsp+0h] [xbp+0h]
  int v529;                   // [xsp+0h] [xbp+0h]
  int v530;                   // [xsp+0h] [xbp+0h]
  int v531;                   // [xsp+0h] [xbp+0h]
  int v532;                   // [xsp+0h] [xbp+0h]
  int v533;                   // [xsp+0h] [xbp+0h]
  int v534;                   // [xsp+0h] [xbp+0h]
  int v535;                   // [xsp+0h] [xbp+0h]
  int v536;                   // [xsp+0h] [xbp+0h]
  int v537;                   // [xsp+0h] [xbp+0h]
  int v538;                   // [xsp+0h] [xbp+0h]
  int v539;                   // [xsp+0h] [xbp+0h]
  int v540;                   // [xsp+0h] [xbp+0h]
  int v541;                   // [xsp+0h] [xbp+0h]
  int v542;                   // [xsp+0h] [xbp+0h]
  int v543;                   // [xsp+0h] [xbp+0h]
  int v544;                   // [xsp+0h] [xbp+0h]
  int v545;                   // [xsp+0h] [xbp+0h]
  int v546;                   // [xsp+0h] [xbp+0h]
  int v547;                   // [xsp+0h] [xbp+0h]
  int v548;                   // [xsp+0h] [xbp+0h]
  int v549;                   // [xsp+0h] [xbp+0h]
  int v550;                   // [xsp+0h] [xbp+0h]
  int v551;                   // [xsp+0h] [xbp+0h]
  int v552;                   // [xsp+0h] [xbp+0h]
  int v553;                   // [xsp+0h] [xbp+0h]
  int v554;                   // [xsp+0h] [xbp+0h]
  int v555;                   // [xsp+0h] [xbp+0h]
  int v556;                   // [xsp+0h] [xbp+0h]
  int v557;                   // [xsp+0h] [xbp+0h]
  int v558;                   // [xsp+0h] [xbp+0h]
  int v559;                   // [xsp+8h] [xbp+8h]
  int v560;                   // [xsp+8h] [xbp+8h]
  int v561;                   // [xsp+8h] [xbp+8h]
  int v562;                   // [xsp+8h] [xbp+8h]
  int v563;                   // [xsp+8h] [xbp+8h]
  int v564;                   // [xsp+8h] [xbp+8h]
  int v565;                   // [xsp+8h] [xbp+8h]
  int v566;                   // [xsp+8h] [xbp+8h]
  int v567;                   // [xsp+8h] [xbp+8h]
  int v568;                   // [xsp+8h] [xbp+8h]
  int v569;                   // [xsp+8h] [xbp+8h]
  int v570;                   // [xsp+8h] [xbp+8h]
  int v571;                   // [xsp+8h] [xbp+8h]
  int v572;                   // [xsp+8h] [xbp+8h]
  int v573;                   // [xsp+8h] [xbp+8h]
  int v574;                   // [xsp+8h] [xbp+8h]
  int v575;                   // [xsp+8h] [xbp+8h]
  int v576;                   // [xsp+8h] [xbp+8h]
  int v577;                   // [xsp+8h] [xbp+8h]
  int v578;                   // [xsp+8h] [xbp+8h]
  int v579;                   // [xsp+8h] [xbp+8h]
  int v580;                   // [xsp+8h] [xbp+8h]
  int v581;                   // [xsp+8h] [xbp+8h]
  int v582;                   // [xsp+8h] [xbp+8h]
  int v583;                   // [xsp+8h] [xbp+8h]
  int v584;                   // [xsp+8h] [xbp+8h]
  int v585;                   // [xsp+8h] [xbp+8h]
  int v586;                   // [xsp+8h] [xbp+8h]
  int v587;                   // [xsp+8h] [xbp+8h]
  int v588;                   // [xsp+8h] [xbp+8h]
  int v589;                   // [xsp+8h] [xbp+8h]
  int v590;                   // [xsp+8h] [xbp+8h]
  int v591;                   // [xsp+8h] [xbp+8h]
  int v592;                   // [xsp+8h] [xbp+8h]
  int v593;                   // [xsp+8h] [xbp+8h]
  int v594;                   // [xsp+8h] [xbp+8h]
  int v595;                   // [xsp+8h] [xbp+8h]
  int v596;                   // [xsp+8h] [xbp+8h]
  int v597;                   // [xsp+8h] [xbp+8h]
  int v598;                   // [xsp+8h] [xbp+8h]
  int v599;                   // [xsp+8h] [xbp+8h]
  int v600;                   // [xsp+8h] [xbp+8h]
  int v601;                   // [xsp+8h] [xbp+8h]
  int v602;                   // [xsp+8h] [xbp+8h]
  int v603;                   // [xsp+8h] [xbp+8h]
  int v604;                   // [xsp+8h] [xbp+8h]
  int v605;                   // [xsp+8h] [xbp+8h]
  int v606;                   // [xsp+10h] [xbp+10h]
  int v607;                   // [xsp+10h] [xbp+10h]
  int v608;                   // [xsp+10h] [xbp+10h]
  int v609;                   // [xsp+10h] [xbp+10h]
  int v610;                   // [xsp+10h] [xbp+10h]
  int v611;                   // [xsp+10h] [xbp+10h]
  int v612;                   // [xsp+10h] [xbp+10h]
  int v613;                   // [xsp+10h] [xbp+10h]
  int v614;                   // [xsp+10h] [xbp+10h]
  int v615;                   // [xsp+10h] [xbp+10h]
  int v616;                   // [xsp+10h] [xbp+10h]
  int v617;                   // [xsp+10h] [xbp+10h]
  int v618;                   // [xsp+10h] [xbp+10h]
  int v619;                   // [xsp+10h] [xbp+10h]
  int v620;                   // [xsp+10h] [xbp+10h]
  int v621;                   // [xsp+10h] [xbp+10h]
  int v622;                   // [xsp+10h] [xbp+10h]
  int v623;                   // [xsp+10h] [xbp+10h]
  int v624;                   // [xsp+10h] [xbp+10h]
  int v625;                   // [xsp+10h] [xbp+10h]
  int v626;                   // [xsp+10h] [xbp+10h]
  int v627;                   // [xsp+10h] [xbp+10h]
  int v628;                   // [xsp+10h] [xbp+10h]
  int v629;                   // [xsp+10h] [xbp+10h]
  int v630;                   // [xsp+10h] [xbp+10h]
  int v631;                   // [xsp+10h] [xbp+10h]
  int v632;                   // [xsp+10h] [xbp+10h]
  int v633;                   // [xsp+10h] [xbp+10h]
  int v634;                   // [xsp+10h] [xbp+10h]
  int v635;                   // [xsp+10h] [xbp+10h]
  int v636;                   // [xsp+10h] [xbp+10h]
  int v637;                   // [xsp+10h] [xbp+10h]
  int v638;                   // [xsp+10h] [xbp+10h]
  int v639;                   // [xsp+10h] [xbp+10h]
  int v640;                   // [xsp+10h] [xbp+10h]
  int v641;                   // [xsp+10h] [xbp+10h]
  int v642;                   // [xsp+10h] [xbp+10h]
  int v643;                   // [xsp+10h] [xbp+10h]
  int v644;                   // [xsp+10h] [xbp+10h]
  int v645;                   // [xsp+10h] [xbp+10h]
  int v646;                   // [xsp+10h] [xbp+10h]
  int v647;                   // [xsp+10h] [xbp+10h]
  int v648;                   // [xsp+10h] [xbp+10h]
  int v649;                   // [xsp+10h] [xbp+10h]
  int v650;                   // [xsp+10h] [xbp+10h]
  int v651;                   // [xsp+10h] [xbp+10h]
  int v652;                   // [xsp+10h] [xbp+10h]
  int v653;                   // [xsp+18h] [xbp+18h]
  int v654;                   // [xsp+18h] [xbp+18h]
  int v655;                   // [xsp+18h] [xbp+18h]
  int v656;                   // [xsp+18h] [xbp+18h]
  int v657;                   // [xsp+18h] [xbp+18h]
  int v658;                   // [xsp+18h] [xbp+18h]
  int v659;                   // [xsp+18h] [xbp+18h]
  int v660;                   // [xsp+18h] [xbp+18h]
  int v661;                   // [xsp+18h] [xbp+18h]
  int v662;                   // [xsp+18h] [xbp+18h]
  int v663;                   // [xsp+18h] [xbp+18h]
  int v664;                   // [xsp+18h] [xbp+18h]
  int v665;                   // [xsp+18h] [xbp+18h]
  int v666;                   // [xsp+18h] [xbp+18h]
  int v667;                   // [xsp+18h] [xbp+18h]
  int v668;                   // [xsp+18h] [xbp+18h]
  int v669;                   // [xsp+18h] [xbp+18h]
  int v670;                   // [xsp+18h] [xbp+18h]
  int v671;                   // [xsp+18h] [xbp+18h]
  int v672;                   // [xsp+18h] [xbp+18h]
  int v673;                   // [xsp+18h] [xbp+18h]
  int v674;                   // [xsp+18h] [xbp+18h]
  int v675;                   // [xsp+18h] [xbp+18h]
  int v676;                   // [xsp+18h] [xbp+18h]
  int v677;                   // [xsp+18h] [xbp+18h]
  int v678;                   // [xsp+18h] [xbp+18h]
  int v679;                   // [xsp+18h] [xbp+18h]
  int v680;                   // [xsp+18h] [xbp+18h]
  int v681;                   // [xsp+18h] [xbp+18h]
  int v682;                   // [xsp+18h] [xbp+18h]
  int v683;                   // [xsp+18h] [xbp+18h]
  int v684;                   // [xsp+18h] [xbp+18h]
  int v685;                   // [xsp+18h] [xbp+18h]
  int v686;                   // [xsp+18h] [xbp+18h]
  int v687;                   // [xsp+18h] [xbp+18h]
  int v688;                   // [xsp+18h] [xbp+18h]
  int v689;                   // [xsp+18h] [xbp+18h]
  int v690;                   // [xsp+18h] [xbp+18h]
  int v691;                   // [xsp+18h] [xbp+18h]
  int v692;                   // [xsp+18h] [xbp+18h]
  int v693;                   // [xsp+18h] [xbp+18h]
  int v694;                   // [xsp+18h] [xbp+18h]
  int v695;                   // [xsp+18h] [xbp+18h]
  int v696;                   // [xsp+18h] [xbp+18h]
  int v697;                   // [xsp+18h] [xbp+18h]
  int v698;                   // [xsp+18h] [xbp+18h]
  int v699;                   // [xsp+18h] [xbp+18h]
  int v700;                   // [xsp+20h] [xbp+20h]
  int v701;                   // [xsp+20h] [xbp+20h]
  int v702;                   // [xsp+20h] [xbp+20h]
  int v703;                   // [xsp+20h] [xbp+20h]
  int v704;                   // [xsp+20h] [xbp+20h]
  int v705;                   // [xsp+20h] [xbp+20h]
  int v706;                   // [xsp+20h] [xbp+20h]
  int v707;                   // [xsp+20h] [xbp+20h]
  int v708;                   // [xsp+20h] [xbp+20h]
  int v709;                   // [xsp+20h] [xbp+20h]
  int v710;                   // [xsp+20h] [xbp+20h]
  int v711;                   // [xsp+20h] [xbp+20h]
  int v712;                   // [xsp+20h] [xbp+20h]
  int v713;                   // [xsp+20h] [xbp+20h]
  int v714;                   // [xsp+20h] [xbp+20h]
  int v715;                   // [xsp+20h] [xbp+20h]
  void *v716;                 // [xsp+20h] [xbp+20h]
  void *v717;                 // [xsp+20h] [xbp+20h]
  int v718;                   // [xsp+20h] [xbp+20h]
  int v719;                   // [xsp+20h] [xbp+20h]
  int v720;                   // [xsp+20h] [xbp+20h]
  int v721;                   // [xsp+20h] [xbp+20h]
  int v722;                   // [xsp+20h] [xbp+20h]
  int v723;                   // [xsp+20h] [xbp+20h]
  int v724;                   // [xsp+20h] [xbp+20h]
  int v725;                   // [xsp+20h] [xbp+20h]
  int v726;                   // [xsp+20h] [xbp+20h]
  int v727;                   // [xsp+20h] [xbp+20h]
  int v728;                   // [xsp+20h] [xbp+20h]
  int v729;                   // [xsp+20h] [xbp+20h]
  int v730;                   // [xsp+20h] [xbp+20h]
  int v731;                   // [xsp+20h] [xbp+20h]
  int v732;                   // [xsp+20h] [xbp+20h]
  int v733;                   // [xsp+20h] [xbp+20h]
  int v734;                   // [xsp+20h] [xbp+20h]
  int v735;                   // [xsp+20h] [xbp+20h]
  int v736;                   // [xsp+20h] [xbp+20h]
  int v737;                   // [xsp+20h] [xbp+20h]
  int v738;                   // [xsp+20h] [xbp+20h]
  int v739;                   // [xsp+20h] [xbp+20h]
  int v740;                   // [xsp+20h] [xbp+20h]
  int v741;                   // [xsp+20h] [xbp+20h]
  int v742;                   // [xsp+20h] [xbp+20h]
  int v743;                   // [xsp+20h] [xbp+20h]
  int v744;                   // [xsp+20h] [xbp+20h]
  int v745;                   // [xsp+20h] [xbp+20h]
  int v746;                   // [xsp+20h] [xbp+20h]
  int v747;                   // [xsp+28h] [xbp+28h]
  int v748;                   // [xsp+28h] [xbp+28h]
  int v749;                   // [xsp+28h] [xbp+28h]
  int v750;                   // [xsp+28h] [xbp+28h]
  int v751;                   // [xsp+28h] [xbp+28h]
  int v752;                   // [xsp+28h] [xbp+28h]
  int v753;                   // [xsp+28h] [xbp+28h]
  int v754;                   // [xsp+28h] [xbp+28h]
  int v755;                   // [xsp+28h] [xbp+28h]
  int v756;                   // [xsp+28h] [xbp+28h]
  int v757;                   // [xsp+28h] [xbp+28h]
  int v758;                   // [xsp+28h] [xbp+28h]
  int v759;                   // [xsp+28h] [xbp+28h]
  int v760;                   // [xsp+28h] [xbp+28h]
  int v761;                   // [xsp+28h] [xbp+28h]
  int v762;                   // [xsp+28h] [xbp+28h]
  int v763;                   // [xsp+28h] [xbp+28h]
  int v764;                   // [xsp+28h] [xbp+28h]
  int v765;                   // [xsp+28h] [xbp+28h]
  int v766;                   // [xsp+28h] [xbp+28h]
  int v767;                   // [xsp+28h] [xbp+28h]
  int v768;                   // [xsp+28h] [xbp+28h]
  int v769;                   // [xsp+28h] [xbp+28h]
  int v770;                   // [xsp+28h] [xbp+28h]
  int v771;                   // [xsp+28h] [xbp+28h]
  int v772;                   // [xsp+28h] [xbp+28h]
  int v773;                   // [xsp+28h] [xbp+28h]
  int v774;                   // [xsp+28h] [xbp+28h]
  int v775;                   // [xsp+28h] [xbp+28h]
  int v776;                   // [xsp+28h] [xbp+28h]
  int v777;                   // [xsp+28h] [xbp+28h]
  int v778;                   // [xsp+28h] [xbp+28h]
  int v779;                   // [xsp+28h] [xbp+28h]
  int v780;                   // [xsp+28h] [xbp+28h]
  int v781;                   // [xsp+28h] [xbp+28h]
  int v782;                   // [xsp+28h] [xbp+28h]
  int v783;                   // [xsp+28h] [xbp+28h]
  int v784;                   // [xsp+28h] [xbp+28h]
  int v785;                   // [xsp+28h] [xbp+28h]
  int v786;                   // [xsp+28h] [xbp+28h]
  int v787;                   // [xsp+28h] [xbp+28h]
  int v788;                   // [xsp+28h] [xbp+28h]
  int v789;                   // [xsp+28h] [xbp+28h]
  int v790;                   // [xsp+28h] [xbp+28h]
  int v791;                   // [xsp+28h] [xbp+28h]
  int v792;                   // [xsp+30h] [xbp+30h]
  int v793;                   // [xsp+30h] [xbp+30h]
  int v794;                   // [xsp+30h] [xbp+30h]
  int v795;                   // [xsp+30h] [xbp+30h]
  int v796;                   // [xsp+30h] [xbp+30h]
  int v797;                   // [xsp+30h] [xbp+30h]
  int v798;                   // [xsp+30h] [xbp+30h]
  int v799;                   // [xsp+30h] [xbp+30h]
  int v800;                   // [xsp+30h] [xbp+30h]
  int v801;                   // [xsp+30h] [xbp+30h]
  int v802;                   // [xsp+30h] [xbp+30h]
  int v803;                   // [xsp+30h] [xbp+30h]
  int v804;                   // [xsp+30h] [xbp+30h]
  int v805;                   // [xsp+30h] [xbp+30h]
  int v806;                   // [xsp+30h] [xbp+30h]
  int v807;                   // [xsp+30h] [xbp+30h]
  int v808;                   // [xsp+30h] [xbp+30h]
  int v809;                   // [xsp+30h] [xbp+30h]
  int v810;                   // [xsp+30h] [xbp+30h]
  int v811;                   // [xsp+30h] [xbp+30h]
  int v812;                   // [xsp+30h] [xbp+30h]
  int v813;                   // [xsp+30h] [xbp+30h]
  int v814;                   // [xsp+30h] [xbp+30h]
  int v815;                   // [xsp+30h] [xbp+30h]
  int v816;                   // [xsp+30h] [xbp+30h]
  int v817;                   // [xsp+30h] [xbp+30h]
  int v818;                   // [xsp+30h] [xbp+30h]
  int v819;                   // [xsp+30h] [xbp+30h]
  int v820;                   // [xsp+30h] [xbp+30h]
  int v821;                   // [xsp+30h] [xbp+30h]
  int v822;                   // [xsp+30h] [xbp+30h]
  int v823;                   // [xsp+30h] [xbp+30h]
  int v824;                   // [xsp+30h] [xbp+30h]
  int v825;                   // [xsp+30h] [xbp+30h]
  int v826;                   // [xsp+30h] [xbp+30h]
  int v827;                   // [xsp+30h] [xbp+30h]
  int v828;                   // [xsp+30h] [xbp+30h]
  int v829;                   // [xsp+30h] [xbp+30h]
  int v830;                   // [xsp+30h] [xbp+30h]
  int v831;                   // [xsp+30h] [xbp+30h]
  int v832;                   // [xsp+30h] [xbp+30h]
  int v833;                   // [xsp+30h] [xbp+30h]
  int v834;                   // [xsp+30h] [xbp+30h]
  int v835;                   // [xsp+30h] [xbp+30h]
  int v836;                   // [xsp+30h] [xbp+30h]
  int v837;                   // [xsp+38h] [xbp+38h]
  int v838;                   // [xsp+38h] [xbp+38h]
  int v839;                   // [xsp+38h] [xbp+38h]
  int v840;                   // [xsp+38h] [xbp+38h]
  int v841;                   // [xsp+38h] [xbp+38h]
  int v842;                   // [xsp+38h] [xbp+38h]
  int v843;                   // [xsp+38h] [xbp+38h]
  int v844;                   // [xsp+38h] [xbp+38h]
  int v845;                   // [xsp+38h] [xbp+38h]
  int v846;                   // [xsp+38h] [xbp+38h]
  int v847;                   // [xsp+38h] [xbp+38h]
  int v848;                   // [xsp+38h] [xbp+38h]
  int v849;                   // [xsp+38h] [xbp+38h]
  int v850;                   // [xsp+38h] [xbp+38h]
  int v851;                   // [xsp+38h] [xbp+38h]
  int v852;                   // [xsp+38h] [xbp+38h]
  int v853;                   // [xsp+38h] [xbp+38h]
  int v854;                   // [xsp+38h] [xbp+38h]
  int v855;                   // [xsp+38h] [xbp+38h]
  int v856;                   // [xsp+38h] [xbp+38h]
  int v857;                   // [xsp+38h] [xbp+38h]
  int v858;                   // [xsp+38h] [xbp+38h]
  int v859;                   // [xsp+38h] [xbp+38h]
  int v860;                   // [xsp+38h] [xbp+38h]
  int v861;                   // [xsp+38h] [xbp+38h]
  int v862;                   // [xsp+38h] [xbp+38h]
  int v863;                   // [xsp+38h] [xbp+38h]
  int v864;                   // [xsp+38h] [xbp+38h]
  int v865;                   // [xsp+38h] [xbp+38h]
  int v866;                   // [xsp+38h] [xbp+38h]
  int v867;                   // [xsp+38h] [xbp+38h]
  int v868;                   // [xsp+38h] [xbp+38h]
  int v869;                   // [xsp+38h] [xbp+38h]
  int v870;                   // [xsp+38h] [xbp+38h]
  int v871;                   // [xsp+38h] [xbp+38h]
  int v872;                   // [xsp+38h] [xbp+38h]
  int v873;                   // [xsp+38h] [xbp+38h]
  int v874;                   // [xsp+38h] [xbp+38h]
  int v875;                   // [xsp+38h] [xbp+38h]
  int v876;                   // [xsp+38h] [xbp+38h]
  int v877;                   // [xsp+38h] [xbp+38h]
  int v878;                   // [xsp+38h] [xbp+38h]
  int v879;                   // [xsp+38h] [xbp+38h]
  int v880;                   // [xsp+38h] [xbp+38h]
  int v881;                   // [xsp+38h] [xbp+38h]
  int v882;                   // [xsp+40h] [xbp+40h]
  void *v883;                 // [xsp+40h] [xbp+40h]
  void *v884;                 // [xsp+40h] [xbp+40h]
  void *v885;                 // [xsp+40h] [xbp+40h]
  int v886;                   // [xsp+40h] [xbp+40h]
  int v887;                   // [xsp+40h] [xbp+40h]
  void *v888;                 // [xsp+40h] [xbp+40h]
  int v889;                   // [xsp+40h] [xbp+40h]
  int v890;                   // [xsp+40h] [xbp+40h]
  int v891;                   // [xsp+40h] [xbp+40h]
  int v892;                   // [xsp+40h] [xbp+40h]
  int v893;                   // [xsp+40h] [xbp+40h]
  int v894;                   // [xsp+40h] [xbp+40h]
  int v895;                   // [xsp+40h] [xbp+40h]
  int v896;                   // [xsp+40h] [xbp+40h]
  void *v897;                 // [xsp+40h] [xbp+40h]
  void *v898;                 // [xsp+40h] [xbp+40h]
  void *v899;                 // [xsp+40h] [xbp+40h]
  void *v900;                 // [xsp+40h] [xbp+40h]
  void *v901;                 // [xsp+40h] [xbp+40h]
  void *v902;                 // [xsp+40h] [xbp+40h]
  void *v903;                 // [xsp+40h] [xbp+40h]
  void *v904;                 // [xsp+40h] [xbp+40h]
  void *v905;                 // [xsp+40h] [xbp+40h]
  void *v906;                 // [xsp+40h] [xbp+40h]
  int v907;                   // [xsp+40h] [xbp+40h]
  int v908;                   // [xsp+40h] [xbp+40h]
  int v909;                   // [xsp+40h] [xbp+40h]
  int v910;                   // [xsp+40h] [xbp+40h]
  int v911;                   // [xsp+40h] [xbp+40h]
  int v912;                   // [xsp+40h] [xbp+40h]
  int v913;                   // [xsp+40h] [xbp+40h]
  void *v914;                 // [xsp+40h] [xbp+40h]
  int v915;                   // [xsp+40h] [xbp+40h]
  void *v916;                 // [xsp+40h] [xbp+40h]
  void *v917;                 // [xsp+40h] [xbp+40h]
  void *v918;                 // [xsp+40h] [xbp+40h]
  void *v919;                 // [xsp+40h] [xbp+40h]
  void *v920;                 // [xsp+40h] [xbp+40h]
  void *v921;                 // [xsp+40h] [xbp+40h]
  int v922;                   // [xsp+40h] [xbp+40h]
  int v923;                   // [xsp+40h] [xbp+40h]
  int v924;                   // [xsp+40h] [xbp+40h]
  int v925;                   // [xsp+40h] [xbp+40h]
  int v926;                   // [xsp+40h] [xbp+40h]
  int v927;                   // [xsp+48h] [xbp+48h]
  int v928;                   // [xsp+48h] [xbp+48h]
  int v929;                   // [xsp+48h] [xbp+48h]
  int v930;                   // [xsp+48h] [xbp+48h]
  int v931;                   // [xsp+48h] [xbp+48h]
  int v932;                   // [xsp+48h] [xbp+48h]
  int v933;                   // [xsp+48h] [xbp+48h]
  int v934;                   // [xsp+48h] [xbp+48h]
  int v935;                   // [xsp+48h] [xbp+48h]
  int v936;                   // [xsp+48h] [xbp+48h]
  int v937;                   // [xsp+48h] [xbp+48h]
  int v938;                   // [xsp+48h] [xbp+48h]
  int v939;                   // [xsp+48h] [xbp+48h]
  int v940;                   // [xsp+48h] [xbp+48h]
  int v941;                   // [xsp+48h] [xbp+48h]
  int v942;                   // [xsp+48h] [xbp+48h]
  int v943;                   // [xsp+48h] [xbp+48h]
  int v944;                   // [xsp+48h] [xbp+48h]
  int v945;                   // [xsp+48h] [xbp+48h]
  int v946;                   // [xsp+48h] [xbp+48h]
  int v947;                   // [xsp+48h] [xbp+48h]
  int v948;                   // [xsp+48h] [xbp+48h]
  int v949;                   // [xsp+48h] [xbp+48h]
  int v950;                   // [xsp+48h] [xbp+48h]
  void *v951;                 // [xsp+50h] [xbp+50h]
  int v952;                   // [xsp+50h] [xbp+50h]
  void *v953;                 // [xsp+50h] [xbp+50h]
  void *v954;                 // [xsp+50h] [xbp+50h]
  int v955;                   // [xsp+50h] [xbp+50h]
  int v956;                   // [xsp+50h] [xbp+50h]
  int v957;                   // [xsp+50h] [xbp+50h]
  int v958;                   // [xsp+50h] [xbp+50h]
  int v959;                   // [xsp+50h] [xbp+50h]
  int v960;                   // [xsp+50h] [xbp+50h]
  int v961;                   // [xsp+50h] [xbp+50h]
  void *v962;                 // [xsp+50h] [xbp+50h]
  void *v963;                 // [xsp+50h] [xbp+50h]
  int v964;                   // [xsp+50h] [xbp+50h]
  int v965;                   // [xsp+50h] [xbp+50h]
  int v966;                   // [xsp+50h] [xbp+50h]
  void *v967;                 // [xsp+50h] [xbp+50h]
  int v968;                   // [xsp+50h] [xbp+50h]
  void *v969;                 // [xsp+50h] [xbp+50h]
  int v970;                   // [xsp+50h] [xbp+50h]
  int v971;                   // [xsp+50h] [xbp+50h]
  int v972;                   // [xsp+50h] [xbp+50h]
  int v973;                   // [xsp+50h] [xbp+50h]
  int v974;                   // [xsp+50h] [xbp+50h]
  int v975;                   // [xsp+58h] [xbp+58h]
  int v976;                   // [xsp+58h] [xbp+58h]
  int v977;                   // [xsp+58h] [xbp+58h]
  int v978;                   // [xsp+58h] [xbp+58h]
  int v979;                   // [xsp+58h] [xbp+58h]
  int v980;                   // [xsp+58h] [xbp+58h]
  int v981;                   // [xsp+58h] [xbp+58h]
  int v982;                   // [xsp+58h] [xbp+58h]
  int v983;                   // [xsp+58h] [xbp+58h]
  int v984;                   // [xsp+58h] [xbp+58h]
  int v985;                   // [xsp+58h] [xbp+58h]
  int v986;                   // [xsp+58h] [xbp+58h]
  int v987;                   // [xsp+58h] [xbp+58h]
  int v988;                   // [xsp+58h] [xbp+58h]
  int v989;                   // [xsp+58h] [xbp+58h]
  int v990;                   // [xsp+58h] [xbp+58h]
  int v991;                   // [xsp+58h] [xbp+58h]
  int v992;                   // [xsp+58h] [xbp+58h]
  int v993;                   // [xsp+58h] [xbp+58h]
  int v994;                   // [xsp+58h] [xbp+58h]
  int v995;                   // [xsp+58h] [xbp+58h]
  int v996;                   // [xsp+58h] [xbp+58h]
  int v997;                   // [xsp+58h] [xbp+58h]
  int v998;                   // [xsp+58h] [xbp+58h]
  int v999;                   // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1000; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1001; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1002; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1003; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1004; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1005; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1006; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1007; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1008; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1009; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1010; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1011; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1012; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1013; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1014; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1015; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1016; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1017; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1018; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1019; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1020; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1021; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1022; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1023; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1024; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1025; // [xsp+60h] [xbp+60h]
  int v1026;                  // [xsp+60h] [xbp+60h]
  int v1027;                  // [xsp+60h] [xbp+60h]
  int v1028;                  // [xsp+60h] [xbp+60h]
  int v1029;                  // [xsp+60h] [xbp+60h]
  int v1030;                  // [xsp+60h] [xbp+60h]
  int v1031;                  // [xsp+60h] [xbp+60h]
  int v1032;                  // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1033; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1034; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1035; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1036; // [xsp+60h] [xbp+60h]
  hwl::MetricsMonitor *v1037; // [xsp+60h] [xbp+60h]
  int v1038;                  // [xsp+68h] [xbp+68h]
  int v1039;                  // [xsp+68h] [xbp+68h]
  __int64 v1040;              // [xsp+68h] [xbp+68h]
  __int64 v1041;              // [xsp+68h] [xbp+68h]
  __int64 v1042;              // [xsp+68h] [xbp+68h]
  __int64 v1043;              // [xsp+68h] [xbp+68h]
  int v1044;                  // [xsp+68h] [xbp+68h]
  int v1045;                  // [xsp+68h] [xbp+68h]
  int v1046;                  // [xsp+68h] [xbp+68h]
  int v1047;                  // [xsp+68h] [xbp+68h]
  int v1048;                  // [xsp+68h] [xbp+68h]
  int v1049;                  // [xsp+68h] [xbp+68h]
  int v1050;                  // [xsp+68h] [xbp+68h]
  int v1051;                  // [xsp+68h] [xbp+68h]
  int v1052;                  // [xsp+68h] [xbp+68h]
  int v1053;                  // [xsp+68h] [xbp+68h]
  int v1054;                  // [xsp+68h] [xbp+68h]
  int v1055;                  // [xsp+68h] [xbp+68h]
  int v1056;                  // [xsp+68h] [xbp+68h]
  int v1057;                  // [xsp+68h] [xbp+68h]
  int v1058;                  // [xsp+68h] [xbp+68h]
  int v1059;                  // [xsp+68h] [xbp+68h]
  int v1060;                  // [xsp+68h] [xbp+68h]
  int v1061;                  // [xsp+68h] [xbp+68h]
  int v1062;                  // [xsp+68h] [xbp+68h]
  int v1063;                  // [xsp+68h] [xbp+68h]
  void *v1064;                // [xsp+70h] [xbp+70h]
  int v1065;                  // [xsp+70h] [xbp+70h]
  void *v1066;                // [xsp+70h] [xbp+70h]
  void *v1067;                // [xsp+70h] [xbp+70h]
  int v1068;                  // [xsp+70h] [xbp+70h]
  int v1069;                  // [xsp+70h] [xbp+70h]
  int v1070;                  // [xsp+70h] [xbp+70h]
  int v1071;                  // [xsp+70h] [xbp+70h]
  int v1072;                  // [xsp+70h] [xbp+70h]
  int v1073;                  // [xsp+70h] [xbp+70h]
  int v1074;                  // [xsp+70h] [xbp+70h]
  void *v1075;                // [xsp+70h] [xbp+70h]
  void *v1076;                // [xsp+70h] [xbp+70h]
  void *v1077;                // [xsp+70h] [xbp+70h]
  void *v1078;                // [xsp+70h] [xbp+70h]
  void *v1079;                // [xsp+70h] [xbp+70h]
  void *v1080;                // [xsp+70h] [xbp+70h]
  void *v1081;                // [xsp+70h] [xbp+70h]
  void *v1082;                // [xsp+70h] [xbp+70h]
  int v1083;                  // [xsp+70h] [xbp+70h]
  int v1084;                  // [xsp+70h] [xbp+70h]
  int v1085;                  // [xsp+70h] [xbp+70h]
  int v1086;                  // [xsp+70h] [xbp+70h]
  int v1087;                  // [xsp+70h] [xbp+70h]
  int v1088[2];               // [xsp+78h] [xbp+78h] BYREF
  void *v1089;                // [xsp+80h] [xbp+80h] BYREF
  void *v1090;                // [xsp+88h] [xbp+88h]
  void *v1091[2];             // [xsp+90h] [xbp+90h] BYREF

  v1 = *((_DWORD *)this + 4);
  v3 = **((_QWORD **)this + 1);
  g_DEVICE_ID = v1;
  g_maxClockFreq =
      (*(double(__fastcall **)(__int64))(*(_QWORD *)v3 + 96LL))(v3);
  if (*(double *)&g_maxClockFreq <= 0.0) {
    if ((unsigned int)(g_DEVICE_ID - 44) > 0xE) {
      v511 = 0.0;
      v510 = 0LL;
    } else {
      v510 = CSWTCH_444_0[g_DEVICE_ID - 44];
      v511 = (double)(int)v510;
    }
    g_maxClockFreq = *(_QWORD *)&v511;
    g_maxClockFreqIsDefault = 1;
    util::Logger::WriteFormatted(
        2LL,
        "Failed to query the max GPU frequency. Falling back to the default "
        "value for this GPU (%u Hz).",
        v510);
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
    v512,
    v559,
    v606,
    v653,
    v700,
    v747,
    v792,
    v837,
    v882,
    v927,
    v951,
    v975,
    v999,
    v1038,
    v1064);
  hwl::MetricsMonitor::addProfileMetric(v6, v7);
  v14 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v15 = (A8xMetric *)operator new(0x158uLL);
  v16 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_BUSY");
  A8xMetric::A8xMetric(
      v15, 2LL, v16, "% Busy",
      "Percentage utilization of the GPU at the current clock rate.\n"
      "This metric can provide you with a sense of how much time the GPU could "
      "be performing more work but is not. For a ty"
      "pical game / fullscreen application scenario you would want this value "
      "to be 100%.",
      &v1089, 4LL, 4294967273LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v15 = off_F17E8;
  A8xMetric::selectCountable(v15, "RBBM", 3uLL, 0);
  A8xMetric::selectCountable(v15, "CP", 1uLL, 1);
  A8xMetric::selectCountableOnlyForLopc(v15, "BV_CP", 1uLL);
  hwl::MetricsMonitor::addProfileMetric(v14, v15);
  v17 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v18 = (A8xMetric *)operator new(0x158uLL);
  if (g_maxClockFreqIsDefault)
    v19 = "Percentage utilization of the GPU based on the maximum clock rate.\n"
          "Note the actual maximum clock rate for this GPU could not be "
          "queried, so a default value for the GPU will be u"
          "sed. This may result in slightly inaccurate metric values.";
  else
    v19 = "Percentage utilization of the GPU based on the maximum clock rate.";
  v20 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "GPU_PERCENT_UTILIZATION");
  A8xMetric::A8xMetric(v18, 3LL, v20, "GPU % Utilization", v19, &v1089, 4LL,
                       4294967291LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v18 = off_F1820;
  A8xMetric::selectCountable(v18, "RBBM", 3uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v17, v18);
  v21 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v22 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentCPOverhead::PercentCPOverhead(
    (int)v22,
    *((_QWORD *)this + 1),
    v23,
    v24,
    v25,
    v26,
    v27,
    v28,
    v513,
    v560,
    v607,
    v654,
    v701,
    v748,
    v793,
    v838,
    v883);
  hwl::MetricsMonitor::addProfileMetric(v21, v22);
  v29 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v30 = (A8xMetric *)operator new(0x158uLL);
  v31 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "GPU_PERCENT_BUS_BUSY");
  A8xMetric::A8xMetric(
      v30, 5LL, v31, "GPU % Bus Busy",
      "Approximate Percentage of time the GPU's bus to system memoryis busy.",
      &v1089, 4LL, 4294967291LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v30 = off_F1890;
  A8xMetric::selectCountable(v30, "RBBM", 3uLL, 0);
  A8xMetric::selectCountable(v30, "UCHE", 2uLL, 0);
  A8xMetric::selectCountable(v30, 4LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v29, v30);
  v32 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v33 = (A8xMetric *)operator new(0x158uLL);
  v34 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "GPU_EXECUTION_TIME");
  A8xMetric::A8xMetric(v33, 6LL, v34, "GPU Execution Time (ns)",
                       "Time spent executing on the GPU, in nanoseconds.",
                       &v1089, 2LL, 8LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v33 = off_F18C8;
  A8xMetric::selectCountable(v33, "ALWAYSON", 0LL, 0);
  hwl::MetricsMonitor::addProfileMetric(v32, v33);
  v35 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v36 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v36, 7, *((hwl::MetricsMonitor **)this + 1), "GPU Stalls",
                    "GPU metrics that measure stalls within the pipeline.");
  hwl::MetricsMonitor::addProfileMetric(v35, v36);
  v37 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v38 = (A8xMetric *)operator new(0x158uLL);
  v39 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_VERTEX_FETCH_STALL");
  A8xMetric::A8xMetric(
      v38, 8LL, v39, "% Vertex Fetch Stall",
      "Percentage of clock cycles where the GPU cannot make any more requests "
      "for vertex data.\n"
      "A high value for this metric implies the GPU cannot get vertex data "
      "from memory fast enough, and rendering performan"
      "ce may be negatively affected.",
      &v1089, 4LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v38 = off_F1900;
  A8xMetric::selectCountable(v38, "PC", 0x3EuLL, 0);
  A8xMetric::selectCountable(v38, "BV_PC", 0x3EuLL, 0);
  A8xMetric::selectCountable(v38, "RBBM", 3uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v37, v38);
  v40 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v41 = (A8xMetric *)operator new(0x158uLL);
  v42 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_TEXTURE_FETCH_STALL");
  A8xMetric::A8xMetric(
      v41, 9LL, v42, "% Texture Fetch Stall",
      "Percentage of clock cycles where the shader processors cannot make any "
      "more requests for texture data.\n"
      "A high value for this metric implies the shaders cannot get texture "
      "data from the texture pipe (L1, L2 cache or memo"
      "ry) fast enough, and rendering performance may be negatively affected.",
      &v1089, 4LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v41 = off_F1938;
  A8xMetric::selectCountable(v41, "SP", 4uLL, 0);
  A8xMetric::selectCountable(v41, "BV_SP", 4uLL, 0);
  A8xMetric::selectCountable(v41, "RBBM", 3uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v40, v41);
  v43 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v44 = (A8xMetric *)operator new(0x158uLL);
  v45 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "L1_TEXTURE_CACHE_MISS_PER_PIXEL");
  A8xMetric::A8xMetric(
      v44, 10LL, v45, "L1 Texture Cache Miss Per Pixel",
      "Average number of Texture L1 cache misses per pixel.\n"
      "Lower values for this metric imply better memory coherency. If this "
      "value is high, consider using compressed texture"
      "s, reducing texture usage, etc.",
      &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v44 = off_F1970;
  A8xMetric::selectCountable(v44, "TP", 8uLL, 0);
  A8xMetric::selectCountable(v44, "BV_TP", 8uLL, 0);
  A8xMetric::selectCountable(v44, 5LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v43, v44);
  v46 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v47 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentTextureL1Miss::PercentTextureL1Miss(
    (int)v47,
    *((_QWORD *)this + 1),
    v48,
    v49,
    v50,
    v51,
    v52,
    v53,
    v514,
    v561,
    v608,
    v655,
    v702,
    v749,
    v794,
    v839,
    v884);
  hwl::MetricsMonitor::addProfileMetric(v46, v47);
  v1000 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v54 = (A8xMetric *)operator new(0x158uLL);
  v55 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_TEXTURE_L2_MISS");
  A8xMetric::A8xMetric(
      v54, 12LL, v55, "% Texture L2 Miss",
      "Number of L2 texture cache misses divided by L2 texture cache "
      "requests.\n"
      "This metric does not consider how many texture requests are made per "
      "time period, but is simple miss to request ratio.",
      &v1089, 4LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v54 = off_F19E0;
  A8xMetric::selectCountable(v54, "UCHE", 0x1AuLL, 0);
  A8xMetric::selectCountable(v54, "UCHE", 0xCuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1000, v54);
  v1001 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v56 = (A8xMetric *)operator new(0x158uLL);
  v57 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_STALLED_ON_SYSTEM_MEMORY");
  A8xMetric::A8xMetric(
      v56, 13LL, v57, "% Stalled on System Memory",
      (const wchar_t *)"Percentage of cycles the L2 cache is stalled waiting "
                       "for data from system memory.");
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v56 = off_F1A18;
  A8xMetric::selectCountable(v56, "UCHE", 2uLL, 0);
  A8xMetric::selectCountable(v56, "RBBM", 3uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1001, v56);
  v58 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v59 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentICacheMiss::PercentICacheMiss(
    (int)v59,
    *((_QWORD *)this + 1),
    v60,
    v61,
    v62,
    v63,
    v64,
    v65,
    v515,
    v562,
    v609,
    v656,
    v703,
    v750,
    v795,
    v840,
    v885);
  hwl::MetricsMonitor::addProfileMetric(v58, v59);
  v1002 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v66 = (A8xMetric *)operator new(0x158uLL);
  v67 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_BVH_FETCH_STALL");
  A8xMetric::A8xMetric(
      v66, 15LL, v67, "% BVH Fetch Stall",
      "Percentage of clock cycles where the RTU could not make any more "
      "requests for BVH fetch from scheduler. High value f"
      "or this metric implies the RTU cannot fetch BVH nodes fast enough and "
      "performance may be negatively affected.",
      &v1089, 4LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v66 = off_F1A88;
  A8xMetric::selectCountable(v66, "SP", 0x96uLL, 0);
  A8xMetric::selectCountable(v66, "RBBM", 3uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1002, v66);
  v68 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v69 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v69, 16, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Primitive Processing",
                    "Metrics relating to primitive counts, rejection, etc.");
  hwl::MetricsMonitor::addProfileMetric(v68, v69);
  v70 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v71 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PreclippedPolygonsPerSecond::PreclippedPolygonsPerSecond(
    (int)v71,
    *((_QWORD *)this + 1),
    v72,
    v73,
    v74,
    v75,
    v76,
    v77,
    v516,
    v563,
    v610,
    v657,
    v704,
    v751,
    v796,
    v841,
    v886,
    v928,
    v952,
    v976,
    v1002,
    v1039,
    v1065,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v70, v71);
  v1003 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v78 = (A8xMetric *)operator new(0x158uLL);
  v79 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_PRIMS_TRIVIALLY_REJECTED");
  A8xMetric::A8xMetric(
      v78, 18LL, v79, "% Prims Trivially Rejected",
      "Percentage of primitives that are trivially rejected.\n"
      "A primitive can be trivially rejected if it is outside the visible "
      "region of the render surface.  These primitives a"
      "re ignored by the rasterizer.",
      &v1089, 4LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v78 = off_F1AF8;
  A8xMetric::selectCountable(v78, "TSE", 0x27uLL, 0);
  A8xMetric::selectCountable(v78, "TSE", 0x25uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1003, v78);
  v1004 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v80 = (A8xMetric *)operator new(0x158uLL);
  v1040 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_PRIMS_CLIPPED");
  A8xMetric::A8xMetric(
      v80, 19LL, v1040, "% Prims Clipped",
      "Percentage of primitives clipped by the GPU (where new primitives are "
      "generated).\n"
      "For a primitive to be clipped, it has to have a visible portion inside "
      "the viewport but extend outside the 'guardban"
      "d' - an area that surrounds the viewport and significantly reduces the "
      "number of primitives the hardware has to clip.",
      &v1089, 4LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v80 = off_F1B30;
  A8xMetric::selectCountable(v80, "TSE", 0xAuLL, 0);
  A8xMetric::selectCountable(v80, "TSE", 0x25uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1004, v80);
  v1005 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v81 = (A8xMetric *)operator new(0x158uLL);
  v1041 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "AVERAGE_VERTICES_PER_POLYGON");
  A8xMetric::A8xMetric(
      v81, 20LL, v1041, "Average Vertices / Polygon",
      "Average number of vertices per polygon.\nThis will be around 3 for "
      "triangles, and close to 1 for triangle strips.",
      &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v81 = off_F1B68;
  A8xMetric::selectCountable(v81, "PC", 0x49uLL, 0);
  A8xMetric::selectCountable(v81, "BV_PC", 0x49uLL, 0);
  A8xMetric::selectCountable(v81, "TSE", 0x25uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1005, v81);
  v1006 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v82 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::ReusedVerticesPerSecond::ReusedVerticesPerSecond(
    (int)v82,
    *((_QWORD *)this + 1),
    v83,
    v84,
    v85,
    v86,
    v87,
    v88,
    v517,
    v564,
    v611,
    v658,
    v705,
    v752,
    v797,
    v842,
    v887,
    v929,
    v953,
    v977,
    (int)v1006,
    v1041,
    v1066);
  hwl::MetricsMonitor::addProfileMetric(v1007, v82);
  v1008 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v89 = (A8xMetric *)operator new(0x158uLL);
  v1042 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "AVERAGE_POLYGON_AREA");
  A8xMetric::A8xMetric(
      v89, 22LL, v1042, "Average Polygon Area",
      "Average number of pixels per polygon.\n"
      "Adreno's binning architecture will count a primitive for each 'bin' it "
      "covers, so this metric may not exactly match expectations.",
      &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v89 = off_F1BD8;
  A8xMetric::selectCountable(v89, "TSE", 0xFuLL, 0);
  A8xMetric::selectCountable(v89, 5LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v1008, v89);
  v1009 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v90 = (A8xMetric *)operator new(0x158uLL);
  v91 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_LRZ_BUSY");
  A8xMetric::A8xMetric(v90, 23LL, v91, "% LRZ Busy",
                       "Percentage of time the low resolution Z (LRZ) block is "
                       "busy compared to the total GPU activity.",
                       &v1089, 4LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v90 = off_F1C10;
  A8xMetric::selectCountable(v90, "RBBM", 3uLL, 0);
  A8xMetric::selectCountable(v90, "LRZ", 1uLL, 0);
  A8xMetric::selectCountable(v90, "BV_LRZ", 1uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1009, v90);
  v1010 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v92 = (A8xMetric *)operator new(0x158uLL);
  v1043 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "LRZ_PIXELS_KILLED");
  A8xMetric::A8xMetric(
      v92, 24LL, v1043, "LRZ Pixels Killed",
      "Number of pixels killed as a result of low resolution Z (LRZ) tests. "
      "This metric will approach 0 when LRZ is not abl"
      "e to be utilized for any reason.",
      &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v92 = off_F1C48;
  A8xMetric::selectCountable(v92, "LRZ", 0x12uLL, 0);
  A8xMetric::selectCountable(v92, "LRZ", 0x13uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1010, v92);
  v1011 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v93 = (A8xMetric *)operator new(0x158uLL);
  v94 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "LRZ_PRIMS_KILLED");
  A8xMetric::A8xMetric(v93, 25LL, v94, "LRZ Prims Killed",
                       "Number of primitives killed as a result of low "
                       "resolution Z (LRZ) tests.",
                       &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v93 = off_F1C80;
  A8xMetric::selectCountable(v93, "BV_LRZ", 0xDuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1011, v93);
  v95 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v96 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v96, 26, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Shader Processing",
                    "Metrics related to GPU shader processing.");
  hwl::MetricsMonitor::addProfileMetric(v95, v96);
  v97 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v98 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentShadersBusy::PercentShadersBusy(
    (int)v98,
    *((_QWORD *)this + 1),
    v99,
    v100,
    v101,
    v102,
    v103,
    v104,
    v518,
    v565,
    v612,
    v659,
    v706,
    v753,
    v798,
    v843,
    v888);
  hwl::MetricsMonitor::addProfileMetric(v97, v98);
  v1012 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v105 = (A8xMetric *)operator new(0x158uLL);
  v106 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_SHADERS_STALLED");
  A8xMetric::A8xMetric(
      v105, 28LL, v106, "% Shaders Stalled",
      (const wchar_t *)"Percentage of time that all shader cores are idle with "
                       "at least one active wave.");
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v105 = off_F1CF0;
  A8xMetric::selectCountable(v105, "SP", 7uLL, 1);
  A8xMetric::selectCountable(v105, "RBBM", 3uLL, 0);
  A8xMetric::selectCountableOnlyForLopc(v105, "BV_SP", 7uLL);
  hwl::MetricsMonitor::addProfileMetric(v1012, v105);
  v107 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v108 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::VerticesShadedPerSecond::VerticesShadedPerSecond(
    (int)v108,
    *((_QWORD *)this + 1),
    v109,
    v110,
    v111,
    v112,
    v113,
    v114,
    v519,
    v566,
    v613,
    v660,
    v707,
    v754,
    v799,
    v844,
    v889,
    v930,
    v954,
    v978,
    (int)v1012,
    v1043,
    v1067);
  hwl::MetricsMonitor::addProfileMetric(v107, v108);
  v115 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v116 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::FragmentsShadedPerSecond::FragmentsShadedPerSecond(
    (int)v116,
    *((_QWORD *)this + 1),
    v117,
    v118,
    v119,
    v120,
    v121,
    v122,
    v520,
    v567,
    v614,
    v661,
    v708,
    v755,
    v800,
    v845,
    v890,
    v931,
    v955,
    v979,
    v1013,
    v1044,
    v1068,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v115, v116);
  v123 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v124 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::VertexInstructionsPerSecond::VertexInstructionsPerSecond(
    (int)v124,
    *((_QWORD *)this + 1),
    v125,
    v126,
    v127,
    v128,
    v129,
    v130,
    v521,
    v568,
    v615,
    v662,
    v709,
    v756,
    v801,
    v846,
    v891,
    v932,
    v956,
    v980,
    v1014,
    v1045,
    v1069,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v123, v124);
  v131 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v132 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::FragmentInstructionsPerSecond::FragmentInstructionsPerSecond(
    (int)v132,
    *((_QWORD *)this + 1),
    v133,
    v134,
    v135,
    v136,
    v137,
    v138,
    v522,
    v569,
    v616,
    v663,
    v710,
    v757,
    v802,
    v847,
    v892,
    v933,
    v957,
    v981,
    v1015,
    v1046,
    v1070,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v131, v132);
  v139 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v140 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::FragmentALUInstructionsPerSec_Full::FragmentALUInstructionsPerSec_Full(
    (int)v140,
    *((_QWORD *)this + 1),
    v141,
    v142,
    v143,
    v144,
    v145,
    v146,
    v523,
    v570,
    v617,
    v664,
    v711,
    v758,
    v803,
    v848,
    v893,
    v934,
    v958,
    v982,
    v1016,
    v1047,
    v1071,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v139, v140);
  v147 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v148 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::FragmentALUInstructionsPerSec_Half::FragmentALUInstructionsPerSec_Half(
    (int)v148,
    *((_QWORD *)this + 1),
    v149,
    v150,
    v151,
    v152,
    v153,
    v154,
    v524,
    v571,
    v618,
    v665,
    v712,
    v759,
    v804,
    v849,
    v894,
    v935,
    v959,
    v983,
    v1017,
    v1048,
    v1072,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v147, v148);
  v155 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v156 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::FragmentInterpolationInstructionsPerSecond::FragmentInterpolationInstructionsPerSecond(
    (int)v156,
    *((_QWORD *)this + 1),
    v157,
    v158,
    v159,
    v160,
    v161,
    v162,
    v525,
    v572,
    v619,
    v666,
    v713,
    v760,
    v805,
    v850,
    v895,
    v936,
    v960,
    v984,
    v1018,
    v1049,
    v1073,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v155, v156);
  v163 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v164 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::FragmentEFUInstructionsPerSecond::FragmentEFUInstructionsPerSecond(
    (int)v164,
    *((_QWORD *)this + 1),
    v165,
    v166,
    v167,
    v168,
    v169,
    v170,
    v526,
    v573,
    v620,
    v667,
    v714,
    v761,
    v806,
    v851,
    v896,
    v937,
    v961,
    v985,
    v1019,
    v1050,
    v1074,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v163, v164);
  v171 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v172 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::TexturesPerVertex::TexturesPerVertex(
    (int)v172,
    *((_QWORD *)this + 1),
    v173,
    v174,
    v175,
    v176,
    v177,
    v178,
    v527,
    v574,
    v621,
    v668,
    v715,
    v762,
    v807,
    v852,
    v897);
  hwl::MetricsMonitor::addProfileMetric(v171, v172);
  v1020 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v179 = (A8xMetric *)operator new(0x158uLL);
  v180 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "TEXTURES_PER_FRAGMENT");
  A8xMetric::A8xMetric(v179, 38LL, v180, "Textures / Fragment",
                       "Average number of textures referenced per fragment.",
                       &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v179 = off_F1F20;
  A8xMetric::selectCountable(v179, "SP", 0x21uLL, 0);
  A8xMetric::selectCountable(v179, "TP", 0xBuLL, 0);
  A8xMetric::selectCountable(v179, 5LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v1020, v179);
  v181 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v182 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::ALUPerVertex::ALUPerVertex(
    (int)v182,
    *((_QWORD *)this + 1),
    v183,
    v184,
    v185,
    v186,
    v187,
    v188,
    v528,
    v575,
    v622,
    v669,
    v716);
  hwl::MetricsMonitor::addProfileMetric(v181, v182);
  v1021 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v189 = (A8xMetric *)operator new(0x158uLL);
  v190 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "ALU_PER_FRAGMENT");
  A8xMetric::A8xMetric(
      v189, 40LL, v190, "ALU / Fragment",
      "Average number of scalar fragment shader ALU instructions issued per "
      "shaded fragment, expressed as full precision AL"
      "Us (2 mediump = 1 fullp).\n"
      "Includes interpolation instruction.  Does not include vertex shader "
      "instructions.",
      &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v189 = off_F1F90;
  A8xMetric::selectCountable(v189, "SP", 0x28uLL, 0);
  A8xMetric::selectCountable(v189, "SP", 0x29uLL, 0);
  A8xMetric::selectCountable(v189, 0LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v1021, v189);
  v1022 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v191 = (A8xMetric *)operator new(0x158uLL);
  v192 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "EFU_PER_FRAGMENT");
  A8xMetric::A8xMetric(v191, 41LL, v192, "EFU / Fragment",
                       "Average number of scalar fragment shader EFU "
                       "instructions issued per shaded fragment.\n"
                       "Does not include Vertex EFU instructions",
                       &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v191 = off_F1FC8;
  A8xMetric::selectCountable(v191, "SP", 0x27uLL, 0);
  A8xMetric::selectCountable(v191, 0LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v1022, v191);
  v193 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v194 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::EFUPerVertex::EFUPerVertex(
    (int)v194,
    *((_QWORD *)this + 1),
    v195,
    v196,
    v197,
    v198,
    v199,
    v200,
    v529,
    v576,
    v623,
    v670,
    v717);
  hwl::MetricsMonitor::addProfileMetric(v193, v194);
  v1023 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v201 = (A8xMetric *)operator new(0x158uLL);
  v202 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089,
                            "INTERPOLATION_INSTRUCTIONS_PER_FRAGMENT");
  A8xMetric::A8xMetric(v201, 43LL, v202,
                       "Interpolation Instructions / Fragment",
                       "Average number of barycentric interpolation scalar "
                       "instructions issued per shaded fragment.",
                       &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v201 = off_F2038;
  A8xMetric::selectCountable(v201, "SP", 0x2AuLL, 0);
  A8xMetric::selectCountable(v201, 0LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v1023, v201);
  v203 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v204 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentTimeShadingFragments::PercentTimeShadingFragments(
    (int)v204,
    *((_QWORD *)this + 1),
    v205,
    v206,
    v207,
    v208,
    v209,
    v210,
    v530,
    v577,
    v624,
    v671,
    v718,
    v763,
    v808,
    v853,
    v898);
  hwl::MetricsMonitor::addProfileMetric(v203, v204);
  v211 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v212 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentTimeShadingVertices::PercentTimeShadingVertices(
    (int)v212,
    *((_QWORD *)this + 1),
    v213,
    v214,
    v215,
    v216,
    v217,
    v218,
    v531,
    v578,
    v625,
    v672,
    v719,
    v764,
    v809,
    v854,
    v899);
  hwl::MetricsMonitor::addProfileMetric(v211, v212);
  v219 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v220 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentTimeCompute::PercentTimeCompute(
    (int)v220,
    *((_QWORD *)this + 1),
    v221,
    v222,
    v223,
    v224,
    v225,
    v226,
    v532,
    v579,
    v626,
    v673,
    v720,
    v765,
    v810,
    v855,
    v900);
  hwl::MetricsMonitor::addProfileMetric(v219, v220);
  v227 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v228 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentShaderALUCapacityUtilized::PercentShaderALUCapacityUtilized(
    (int)v228,
    *((_QWORD *)this + 1),
    v229,
    v230,
    v231,
    v232,
    v233,
    v234,
    v533,
    v580,
    v627,
    v674,
    v721,
    v766,
    v811,
    v856,
    v901);
  hwl::MetricsMonitor::addProfileMetric(v227, v228);
  v1024 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v235 = (A8xMetric *)operator new(0x158uLL);
  v236 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089,
                            "PERCENT_KERNEL_ALU_CAPACITY_UTILIZED");
  A8xMetric::A8xMetric(
      v235, 48LL, v236, "% Kernel ALU Capacity Utilized",
      "Percent of maximum kernel capacity (ALU operations) utilized.\n"
      "For each cycle that the ALUs are working, the average percentage of the "
      "total ALU capacity that is utilized for that cycle.",
      &v1089, 4LL, 16LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v235 = off_F2150;
  A8xMetric::selectCountable(v235, "SP", 1uLL, 1);
  A8xMetric::selectCountable(v235, "SP", 0x28uLL, 0);
  A8xMetric::selectCountable(v235, "SP", 0x29uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v1024, v235);
  v1025 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v237 = (A8xMetric *)operator new(0x158uLL);
  v238 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_TIME_ALUS_WORKING");
  A8xMetric::A8xMetric(
      v237, 49LL, v238, "% Time ALUs Working",
      "Percentage of time the ALUs are working while the Shaders are busy.",
      &v1089, 4LL, 0xFFFFFFFFLL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v237 = off_F2188;
  A8xMetric::selectCountable(v237, "SP", 1uLL, 1);
  A8xMetric::selectCountable(v237, "SP", 2uLL, 1);
  A8xMetric::selectCountableOnlyForLopc(v237, "BV_SP", 1uLL);
  A8xMetric::selectCountableOnlyForLopc(v237, "BV_SP", 2uLL);
  hwl::MetricsMonitor::addProfileMetric(v1025, v237);
  v239 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v240 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentTimeEFUsWorking::PercentTimeEFUsWorking(
    (int)v240,
    *((_QWORD *)this + 1),
    v241,
    v242,
    v243,
    v244,
    v245,
    v246,
    v534,
    v581,
    v628,
    v675,
    v722,
    v767,
    v812,
    v857,
    v902);
  hwl::MetricsMonitor::addProfileMetric(v239, v240);
  v247 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v248 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentNearestFiltered::PercentNearestFiltered(
    (int)v248,
    *((_QWORD *)this + 1),
    v249,
    v250,
    v251,
    v252,
    v253,
    v254,
    v535,
    v582,
    v629,
    v676,
    v723,
    v768,
    v813,
    v858,
    v903);
  hwl::MetricsMonitor::addProfileMetric(v247, v248);
  v255 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v256 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentLinearFiltered::PercentLinearFiltered(
    (int)v256,
    *((_QWORD *)this + 1),
    v257,
    v258,
    v259,
    v260,
    v261,
    v262,
    v536,
    v583,
    v630,
    v677,
    v724,
    v769,
    v814,
    v859,
    v904);
  hwl::MetricsMonitor::addProfileMetric(v255, v256);
  v263 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v264 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentAnisotropicFiltered::PercentAnisotropicFiltered(
    (int)v264,
    *((_QWORD *)this + 1),
    v265,
    v266,
    v267,
    v268,
    v269,
    v270,
    v537,
    v584,
    v631,
    v678,
    v725,
    v770,
    v815,
    v860,
    v905);
  hwl::MetricsMonitor::addProfileMetric(v263, v264);
  v271 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v272 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentNonBaseLevelTextures::PercentNonBaseLevelTextures(
    (int)v272,
    *((_QWORD *)this + 1),
    v273,
    v274,
    v275,
    v276,
    v277,
    v278,
    v538,
    v585,
    v632,
    v679,
    v726,
    v771,
    v816,
    v861,
    v906);
  hwl::MetricsMonitor::addProfileMetric(v271, v272);
  v279 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v280 = (A8xMetric *)operator new(0x158uLL);
  v281 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_TEXTURE_PIPES_BUSY");
  A8xMetric::A8xMetric(v280, 55LL, v281, "% Texture Pipes Busy",
                       "Percentage of time that any texture pipe is busy.",
                       &v1089, 4LL, 0xFFFFFFFFLL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v280 = off_F22D8;
  A8xMetric::selectCountable(v280, "TP", 1uLL, 1);
  A8xMetric::selectCountable(v280, "RBBM", 3uLL, 0);
  A8xMetric::selectCountableOnlyForLopc(v280, "BV_TP", 1uLL);
  hwl::MetricsMonitor::addProfileMetric(v279, v280);
  v282 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v283 = (A8xMetric *)operator new(0x158uLL);
  v284 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_WAVE_CONTEXT_OCCUPANCY");
  A8xMetric::A8xMetric(
      v283, 56LL, v284, "% Wave Context Occupancy",
      "Average percentage of wave context occupancy per cycle.", &v1089, 4LL,
      0xFFFFFFFFLL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v283 = off_F2310;
  A8xMetric::selectCountable(v283, "SP", 8uLL, 0);
  A8xMetric::selectCountable(v283, "SP", 9uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v282, v283);
  v285 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v286 = (A8xMetric *)operator new(0x158uLL);
  v287 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_RTU_BUSY");
  A8xMetric::A8xMetric(v286, 57LL, v287, "% RTU Busy",
                       "Percentage of time that Ray Tracing Unit in SP is busy "
                       "compared to whole SP.",
                       &v1089, 4LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v286 = off_F2348;
  A8xMetric::selectCountable(v286, "SP", 0x7DuLL, 0);
  A8xMetric::selectCountable(v286, "SP", 1uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v285, v286);
  v288 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v289 = (A8xMetric *)operator new(0x158uLL);
  v290 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089,
                            "RTU_RAY_BOX_INTERSECTIONS_PER_INSTRUCTION");
  A8xMetric::A8xMetric(v289, 58LL, v290,
                       "RTU Ray Box Intersections Per Instruction",
                       "Number of Ray Box intersections per instruction.",
                       &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v289 = off_F2380;
  A8xMetric::selectCountable(v289, "SP", 0x94uLL, 0);
  A8xMetric::selectCountable(v289, "SP", 0x7AuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v288, v289);
  v291 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v292 = (A8xMetric *)operator new(0x158uLL);
  v293 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089,
                            "RTU_RAY_TRIANGLE_INTERSECTIONS_PER_INSTRUCTION");
  A8xMetric::A8xMetric(v292, 59LL, v293,
                       "RTU Ray Triangle Intersections Per Instruction",
                       "Number of Ray Triangle intersections per instruction.",
                       &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v292 = off_F23B8;
  A8xMetric::selectCountable(v292, "SP", 0x95uLL, 0);
  A8xMetric::selectCountable(v292, "SP", 0x7AuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v291, v292);
  v294 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v295 = (A8xMetric *)operator new(0x158uLL);
  v296 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "AVG_BVH_FETCH_LATENCY_CYCLES");
  A8xMetric::A8xMetric(
      v295, 60LL, v296, "Average BVH Fetch Latency Cycles",
      "The Average BVH Fetch Latency cycles is the latency counted from start "
      "of BVH query request till getting BVH Query r"
      "esult back. We want this value to be much less than the RTU Busy cycles "
      "to know that there is no bottleneck present "
      "for BVH nodes fetch.",
      &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v295 = off_F23F0;
  A8xMetric::selectCountable(v295, "SP", 0x8BuLL, 0);
  A8xMetric::selectCountable(v295, "SP", 0x8CuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v294, v295);
  v297 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v298 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v298, 61, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Memory Stats", "GPU memory access related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v297, v298);
  v299 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v300 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::ReadTotalBW::ReadTotalBW(
    (int)v300,
    *((_QWORD *)this + 1),
    v301,
    v302,
    v303,
    v304,
    v305,
    v306,
    v539,
    v586,
    v633,
    v680,
    v727,
    v772,
    v817,
    v862,
    v907,
    v938,
    v962,
    v986,
    (int)v1025,
    v1051,
    v1075);
  hwl::MetricsMonitor::addProfileMetric(v299, v300);
  v307 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v308 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::WriteTotalBW::WriteTotalBW(
    (int)v308,
    *((_QWORD *)this + 1),
    v309,
    v310,
    v311,
    v312,
    v313,
    v314,
    v540,
    v587,
    v634,
    v681,
    v728,
    v773,
    v818,
    v863,
    v908,
    v939,
    v963,
    v987,
    v1026,
    v1052,
    v1076);
  hwl::MetricsMonitor::addProfileMetric(v307, v308);
  v315 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v316 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::TextureMemoryReadBW_BytesPerSecond::TextureMemoryReadBW_BytesPerSecond(
    (int)v316,
    *((_QWORD *)this + 1),
    v317,
    v318,
    v319,
    v320,
    v321,
    v322,
    v541,
    v588,
    v635,
    v682,
    v729,
    v774,
    v819,
    v864,
    v909,
    v940,
    v964,
    v988,
    v1027,
    v1053,
    v1077,
    v1088[0],
    (int)v1089,
    (int)v1090,
    v1091[0]);
  hwl::MetricsMonitor::addProfileMetric(v315, v316);
  v323 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v324 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::UBWCTextureMemoryReadBW_BytesPerSecond::UBWCTextureMemoryReadBW_BytesPerSecond(
    (int)v324,
    *((_QWORD *)this + 1),
    v325,
    v326,
    v327,
    v328,
    v329,
    v330,
    v542,
    v589,
    v636,
    v683,
    v730,
    v775,
    v820,
    v865,
    v910,
    v941,
    v965,
    v989,
    v1028,
    v1054,
    v1078,
    v1088[0],
    (int)v1089,
    (int)v1090,
    v1091[0]);
  hwl::MetricsMonitor::addProfileMetric(v323, v324);
  v331 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v332 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::VertexMemoryRead_BytesPerSecond::VertexMemoryRead_BytesPerSecond(
    (int)v332,
    *((_QWORD *)this + 1),
    v333,
    v334,
    v335,
    v336,
    v337,
    v338,
    v543,
    v590,
    v637,
    v684,
    v731,
    v776,
    v821,
    v866,
    v911,
    v942,
    v966,
    v990,
    v1029,
    v1055,
    v1079,
    v1088[0],
    (int)v1089,
    (int)v1090,
    v1091[0]);
  hwl::MetricsMonitor::addProfileMetric(v331, v332);
  v339 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v340 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::SPMemoryRead_BytesPerSecond::SPMemoryRead_BytesPerSecond(
    (int)v340,
    *((_QWORD *)this + 1),
    v341,
    v342,
    v343,
    v344,
    v345,
    v346,
    v544,
    v591,
    v638,
    v685,
    v732,
    v777,
    v822,
    v867,
    v912,
    v943,
    v967,
    v991,
    v1030,
    v1056,
    v1080);
  hwl::MetricsMonitor::addProfileMetric(v339, v340);
  v347 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v348 = (A8xMetric *)operator new(0x158uLL);
  v349 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "AVG_BYTES_PER_FRAGMENT");
  A8xMetric::A8xMetric(
      v348, 68LL, v349, "Avg Bytes / Fragment",
      "Average number of bytes transferred from main memory for each fragment.",
      &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v348 = off_F2578;
  A8xMetric::selectCountable(v348, "UCHE", 0x1AuLL, 0);
  A8xMetric::selectCountable(v348, 5LL, 0LL);
  hwl::MetricsMonitor::addProfileMetric(v347, v348);
  v350 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v351 = (A8xMetric *)operator new(0x158uLL);
  v352 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "AVG_BYTES_PER_VERTEX");
  A8xMetric::A8xMetric(
      v351, 69LL, v352, "Avg Bytes / Vertex",
      "Average number of bytes transferred from main memory for each vertex.",
      &v1089, 2LL, 4294967279LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v351 = off_F25B0;
  A8xMetric::selectCountable(v351, "UCHE", 0x1BuLL, 0);
  A8xMetric::selectCountable(v351, "PC", 0x49uLL, 0);
  A8xMetric::selectCountable(v351, "BV_PC", 0x49uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v350, v351);
  v353 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v354 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::VisStreamWrites_BytesPersec::VisStreamWrites_BytesPersec(
    (int)v354,
    *((_QWORD *)this + 1),
    v355,
    v356,
    v357,
    v358,
    v359,
    v360,
    v545,
    v592,
    v639,
    v686,
    v733,
    v778,
    v823,
    v868,
    v913,
    v944,
    v968,
    v992,
    v1031,
    v1057,
    v1081,
    v1088[0],
    (int)v1089,
    (int)v1090,
    v1091[0]);
  hwl::MetricsMonitor::addProfileMetric(v353, v354);
  v361 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v362 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::AvgMemoryLatencyCycles::AvgMemoryLatencyCycles(
    (int)v362,
    *((_QWORD *)this + 1),
    v363,
    v364,
    v365,
    v366,
    v367,
    v368,
    v546,
    v593,
    v640,
    v687,
    v734,
    v779,
    v824,
    v869,
    v914);
  hwl::MetricsMonitor::addProfileMetric(v361, v362);
  v369 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v370 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v370, 72, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Preemption", "GPU preemption related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v369, v370);
  v371 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v372 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PreemptionsPerSecond::PreemptionsPerSecond(
    (int)v372,
    *((_QWORD *)this + 1),
    v373,
    v374,
    v375,
    v376,
    v377,
    v378,
    v547,
    v594,
    v641,
    v688,
    v735,
    v780,
    v825,
    v870,
    v915,
    v945,
    v969,
    v993,
    v1032,
    v1058,
    v1082);
  hwl::MetricsMonitor::addProfileMetric(v371, v372);
  v379 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v380 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::AvgPreemptionDelay::AvgPreemptionDelay(
    (int)v380,
    *((_QWORD *)this + 1),
    v381,
    v382,
    v383,
    v384,
    v385,
    v386,
    v548,
    v595,
    v642,
    v689,
    v736,
    v781,
    v826,
    v871,
    v916);
  hwl::MetricsMonitor::addProfileMetric(v379, v380);
  v387 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v388 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::AvgPreemptionSaveTime::AvgPreemptionSaveTime(
    (int)v388,
    *((_QWORD *)this + 1),
    v389,
    v390,
    v391,
    v392,
    v393,
    v394,
    v549,
    v596,
    v643,
    v690,
    v737,
    v782,
    v827,
    v872,
    v917);
  hwl::MetricsMonitor::addProfileMetric(v387, v388);
  v395 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v396 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::AvgPreemptionRestoreTime::AvgPreemptionRestoreTime(
    (int)v396,
    *((_QWORD *)this + 1),
    v397,
    v398,
    v399,
    v400,
    v401,
    v402,
    v550,
    v597,
    v644,
    v691,
    v738,
    v783,
    v828,
    v873,
    v918);
  hwl::MetricsMonitor::addProfileMetric(v395, v396);
  v403 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v404 = (hwl::Label *)operator new(0x128uLL);
  hwl::Label::Label(v404, 77, *((hwl::MetricsMonitor **)this + 1),
                    "GPU Compute", "GPU compute related metrics.");
  hwl::MetricsMonitor::addProfileMetric(v403, v404);
  v405 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v406 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::PercentComputeKernelLoadCycles::PercentComputeKernelLoadCycles(
    (int)v406,
    *((_QWORD *)this + 1),
    v407,
    v408,
    v409,
    v410,
    v411,
    v412,
    v551,
    v598,
    v645,
    v692,
    v739,
    v784,
    v829,
    v874,
    v919);
  hwl::MetricsMonitor::addProfileMetric(v405, v406);
  v413 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v414 = (A8xMetric *)operator new(0x158uLL);
  v415 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_GLOBAL_BUFFER_READ_L2_HIT");
  A8xMetric::A8xMetric(v414, 79LL, v415, "% Global Buffer Read L2 Hit", v416);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v414 = off_F2770;
  A8xMetric::selectCountable(v414, "UCHE", 0x19uLL, 0);
  A8xMetric::selectCountable(v414, "UCHE", 0xBuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v413, v414);
  v417 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v418 = (A8xMetric *)operator new(0x158uLL);
  v419 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_GLOBAL_BUFFER_WRITE_L2_HIT");
  A8xMetric::A8xMetric(v418, 80LL, v419, "% Global Buffer Write L2 Hit", v420);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v418 = off_F27A8;
  A8xMetric::selectCountable(v418, "UCHE", 0x28uLL, 0);
  A8xMetric::selectCountable(v418, "UCHE", 0x15uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v417, v418);
  v421 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v422 = (A8xMetric *)operator new(0x158uLL);
  v423 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_IMAGE_READ_L2_HIT");
  A8xMetric::A8xMetric(
      v422, 81LL, v423, "% Image Read L2 Hit",
      "Percentage of total image read requests that were fulfilled by L2 cache "
      "hit which is populated by looking at the num"
      "ber of read requests that were forwarded to VBIF to read from the "
      "system memory.",
      &v1089, 4LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v422 = off_F27E0;
  A8xMetric::selectCountable(v422, "UCHE", 0x1AuLL, 0);
  A8xMetric::selectCountable(v422, "UCHE", 0xCuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v421, v422);
  v424 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v425 = (A8xMetric *)operator new(0x158uLL);
  v426 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "LOCAL_MEMORY_ATOMIC_INSTRUCTIONS");
  A8xMetric::A8xMetric(v425, 82LL, v426, "Local Memory Atomic Instructions",
                       "Number of Local Memory Atomic Instructions executed by "
                       "SP during a given sample period.",
                       &v1089, 2LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v425 = off_F2818;
  A8xMetric::selectCountable(v425, "SP", 0x1DuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v424, v425);
  v427 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v428 = (A8xMetric *)operator new(0x158uLL);
  v429 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "GLOBAL_MEMORY_ATOMIC_INSTRUCTIONS");
  A8xMetric::A8xMetric(v428, 83LL, v429, "Global Memory Atomic Instructions",
                       "Number of Global Memory Atomic Instructions executed "
                       "by SP during a given sample period.",
                       &v1089, 2LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v428 = off_F2850;
  A8xMetric::selectCountable(v428, "SP", 0x20uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v427, v428);
  v430 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v431 = (A8xMetric *)operator new(0x158uLL);
  v432 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "LOCAL_MEMORY_LOAD_INSTRUCTIONS");
  A8xMetric::A8xMetric(v431, 84LL, v432, "Local Memory Load Instructions",
                       "Number of Local Memory Load Instructions executed by "
                       "SP during a given sample period.",
                       &v1089, 2LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v431 = off_F2888;
  A8xMetric::selectCountable(v431, "SP", 0x1BuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v430, v431);
  v433 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v434 = (A8xMetric *)operator new(0x158uLL);
  *(_QWORD *)v1088 = 35LL;
  v1089 = v1091;
  v435 = *((_QWORD *)this + 1);
  v1089 = (void *)std::string::_M_create(&v1089, v1088, 0LL);
  v1091[0] = *(void **)v1088;
  qmemcpy(v1089, "NUM_GLOBAL_MEMORY_LOAD_INSTRUCTIONS", 35);
  v1090 = *(void **)v1088;
  *((_BYTE *)v1089 + *(_QWORD *)v1088) = 0;
  A8xMetric::A8xMetric(v434, 85LL, v435, "Global Memory Load Instructions",
                       "Number of Global Memory Load Instructions executed by "
                       "SP during a given sample period.",
                       &v1089, 2LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v434 = off_F28C0;
  A8xMetric::selectCountable(v434, "SP", 0x1EuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v433, v434);
  v436 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v437 = (A8xMetric *)operator new(0x158uLL);
  v438 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "LOCAL_MEMORY_STORE_INSTRUCTIONS");
  A8xMetric::A8xMetric(v437, 86LL, v438, "Local Memory Store Instructions",
                       "Number of Local Memory Store Instructions executed by "
                       "SP during a given sample period.",
                       &v1089, 2LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v437 = off_F28F8;
  A8xMetric::selectCountable(v437, "SP", 0x1CuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v436, v437);
  v439 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v440 = (A8xMetric *)operator new(0x158uLL);
  v441 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "GLOBAL_MEMORY_STORE_INSTRUCTIONS");
  A8xMetric::A8xMetric(v440, 87LL, v441, "Global Memory Store Instructions",
                       "Number of Global Memory Store Instructions executed by "
                       "SP during a given sample period.",
                       &v1089, 2LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v440 = off_F2930;
  A8xMetric::selectCountable(v440, "SP", 0x1FuLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v439, v440);
  v442 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v443 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::AvgLoadStoreInstructionsPerCycle::AvgLoadStoreInstructionsPerCycle(
    (int)v443,
    *((_QWORD *)this + 1),
    v444,
    v445,
    v446,
    v447,
    v448,
    v449,
    v552,
    v599,
    v646,
    v693,
    v740,
    v785,
    v830,
    v875,
    v920);
  hwl::MetricsMonitor::addProfileMetric(v442, v443);
  v450 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v451 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::LoadStoreUtilization::LoadStoreUtilization(
    (int)v451,
    *((_QWORD *)this + 1),
    v452,
    v453,
    v454,
    v455,
    v456,
    v457,
    v553,
    v600,
    v647,
    v694,
    v741,
    v786,
    v831,
    v876,
    v921);
  hwl::MetricsMonitor::addProfileMetric(v450, v451);
  v458 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v459 = (A8xMetric *)operator new(0x158uLL);
  v460 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "PERCENT_L1_HIT");
  A8xMetric::A8xMetric(
      v459, 90LL, v460, "% L1 Hit",
      "Percentage of L1 texture cache requests that were hits.", &v1089, 4LL,
      19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v459 = off_F29D8;
  A8xMetric::selectCountable(v459, "TP", 7uLL, 0);
  A8xMetric::selectCountable(v459, "TP", 8uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v458, v459);
  v461 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v462 = (A8xMetric *)operator new(0x158uLL);
  v463 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "BYTES_DATA_WRITE_REQUESTED");
  A8xMetric::A8xMetric(v462, 91LL, v463, "Bytes Data Write Requested",
                       "Number of bytes requested to be written by the GPU.",
                       &v1089, 2LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v462 = off_F2A10;
  A8xMetric::selectCountable(v462, "UCHE", 0x15uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v461, v462);
  v464 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v465 = (A8xMetric *)operator new(0x158uLL);
  v466 = *((_QWORD *)this + 1);
  std::string::basic_string((int)&v1089, "BYTES_DATA_ACTUALLY_WRITTEN");
  A8xMetric::A8xMetric(v465, 92LL, v466, "Bytes Data Actually Written",
                       "Number of bytes requested to be written by the GPU",
                       &v1089, 2LL, 19LL);
  if (v1089 != v1091)
    operator delete(v1089);
  *(_QWORD *)v465 = off_F2A48;
  A8xMetric::selectCountable(v465, "UCHE", 0x28uLL, 0);
  hwl::MetricsMonitor::addProfileMetric(v464, v465);
  v467 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v468 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::GlobalBufferDataReadRequestBW::GlobalBufferDataReadRequestBW(
    (int)v468,
    *((_QWORD *)this + 1),
    v469,
    v470,
    v471,
    v472,
    v473,
    v474,
    v554,
    v601,
    v648,
    v695,
    v742,
    v787,
    v832,
    v877,
    v922,
    v946,
    v970,
    v994,
    v1033,
    v1059,
    v1083,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v467, v468);
  v475 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v476 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::GlobalImageDataReadRequestBW::GlobalImageDataReadRequestBW(
    (int)v476,
    *((_QWORD *)this + 1),
    v477,
    v478,
    v479,
    v480,
    v481,
    v482,
    v555,
    v602,
    v649,
    v696,
    v743,
    v788,
    v833,
    v878,
    v923,
    v947,
    v971,
    v995,
    v1034,
    v1060,
    v1084,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v475, v476);
  v483 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v484 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::GlobalBufferDataReadBW::GlobalBufferDataReadBW(
    (int)v484,
    *((_QWORD *)this + 1),
    v485,
    v486,
    v487,
    v488,
    v489,
    v490,
    v556,
    v603,
    v650,
    v697,
    v744,
    v789,
    v834,
    v879,
    v924,
    v948,
    v972,
    v996,
    v1035,
    v1061,
    v1085,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v483, v484);
  v491 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v492 = (hwl::Metric *)operator new(0x158uLL);
  `anonymous namespace'::GlobalImageUncompressedDataReadBW::GlobalImageUncompressedDataReadBW(
    (int)v492,
    *((_QWORD *)this + 1),
    v493,
    v494,
    v495,
    v496,
    v497,
    v498,
    v557,
    v604,
    v651,
    v698,
    v745,
    v790,
    v835,
    v880,
    v925,
    v949,
    v973,
    v997,
    v1036,
    v1062,
    v1086,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v491, v492);
  v499 = (hwl::MetricsMonitor *)*((_QWORD *)this + 1);
  v500 = (hwl::Metric *)operator new(0x158uLL);
  v501 = *((_QWORD *)this + 1);
  v502 = v500;
  `anonymous namespace'::GlobalImageCompressedDataReadBW::GlobalImageCompressedDataReadBW(
    (int)v500,
    v501,
    v503,
    v504,
    v505,
    v506,
    v507,
    v508,
    v558,
    v605,
    v652,
    v699,
    v746,
    v791,
    v836,
    v881,
    v926,
    v950,
    v974,
    v998,
    v1037,
    v1063,
    v1087,
    v1088[0],
    v1089);
  hwl::MetricsMonitor::addProfileMetric(v499, v502);
  return 1LL;
}