#include <hls_stream.h>
#include "ap_int.h"
#include <stdint.h>
#include <iostream>
#include <fstream>
#include <iomanip>

#define TASK_R 0
#define TASK_W 1

#define LEN_WIN 1024
#define WIDTH_WINIDX 10
#define NUM_PKTIDX 4294967296
#define WIDTH_PKTIDX 32
#define NUM_STALLCYCLE 400
//#define NUM_OOO 8

#define WINSTATUS_NOTFULL 0
#define WINSTATUS_FULL    1

typedef ap_uint<64> var_stallCycle;
typedef ap_uint<WIDTH_WINIDX> var_winIdx;
typedef ap_uint<WIDTH_PKTIDX> var_pktIdx;
typedef ap_uint<512> var_pktSeg;
typedef ap_uint<2> var_pktStatus;
typedef ap_uint<2> var_winStatus;
//typedef ap_uint<1> var_returnFlag;

typedef struct cacheInfo{
	var_pktIdx	pktIdx;
	var_winIdx  winIdx;
} struct_cacheInfo;

typedef struct sendInfo{
	var_pktIdx	pktIdx;
	ap_uint<1>  ifStall;
} struct_sendInfo;

typedef struct pkt{
	ap_uint<512> data;
	ap_uint<64>  keep;
	ap_uint<1>   last;
} struct_pkt;

typedef struct axi_aw{
	ap_uint<34>		awaddr;
	ap_uint<2>		awburst;
	ap_uint<4>		awcache;
	ap_uint<6>		awid;
	ap_uint<8>		awlen;
	ap_uint<2>		awlock;
	ap_uint<3>		awprot;
	ap_uint<4>		awqos;
	ap_uint<3>		awsize;
} struct_axi_aw;

typedef struct axi_w{
	ap_uint<512>	wdata;
	ap_uint<1>		wlast;
	ap_uint<64>		wstrb;
} struct_axi_w;

typedef struct axi_ar{
	ap_uint<34>		araddr;
	ap_uint<2>		arburst;
	ap_uint<4>		arcache;
	ap_uint<6>		arid;
	ap_uint<8>		arlen;
	ap_uint<2>		arlock;
	ap_uint<3>		arprot;
	ap_uint<4>		arqos;
	ap_uint<3>		arsize;
} struct_axi_ar;

typedef struct axi_r{
	ap_uint<512>	rdata;
	ap_uint<1>		rlast;
	ap_uint<2>		rresp;
	ap_uint<6>		rid;
} struct_axi_r;
