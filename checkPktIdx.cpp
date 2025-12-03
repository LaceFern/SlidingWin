#include "utils.hpp"

var_pktIdx pktIdxPlusOne(
		var_pktIdx wire_pktIdx
){
	var_pktIdx wire_pktIdxNew;
	if(wire_pktIdx == NUM_PKTIDX - 1){
		wire_pktIdxNew = 0;
	}
	else{
		wire_pktIdxNew = wire_pktIdx + 1;
	}
	return wire_pktIdxNew;
}

void checkPktIdx(
		hls::stream<var_pktIdx >& axis_pktIdx4Rcv_in,
		ap_uint<1>& check_oooFlag,
		ap_uint<64>& check_timeCycle,
		ap_uint<64>& check_pktCount,
		ap_uint<1>& check_pktComFlag,
		var_pktIdx& check_pktComIdx
){
#pragma HLS INTERFACE axis register both port=axis_pktIdx4Rcv_in
#pragma HLS INTERFACE ap_none register port=check_oooFlag
#pragma HLS INTERFACE ap_none register port=check_timeCycle
#pragma HLS INTERFACE ap_none register port=check_pktCount
#pragma HLS INTERFACE ap_none register port=check_pktComFlag
#pragma HLS INTERFACE ap_none register port=check_pktComIdx
#pragma HLS INTERFACE ap_ctrl_none port=return

#pragma HLS PIPELINE II=1

	static var_pktIdx pktIdx = 0;
	static ap_uint<64> timeCycle = 0;
	static ap_uint<64> pktCount = 0;
#pragma HLS reset variable=pktIdx
#pragma HLS reset variable=timeCycle
#pragma HLS reset variable=pktCount

	ap_uint<1> wire_check_oooFlag = 0;
	ap_uint<1> wire_check_pktComFlag = 0;
	var_pktIdx wire_check_pktComIdx = 0;
	ap_uint<64> wire_timeCycle = timeCycle;
	ap_uint<64> wire_pktCount = pktCount;

	if(!axis_pktIdx4Rcv_in.empty()){
		var_pktIdx wire_pktIdx4Rcv = axis_pktIdx4Rcv_in.read();
		wire_check_pktComFlag = 1;
		wire_check_pktComIdx = wire_pktIdx4Rcv;
		wire_pktCount = wire_pktCount + 1;

		var_pktIdx wire_pktIdx = pktIdx;
		pktIdx = pktIdxPlusOne(wire_pktIdx);

		if(wire_pktIdx4Rcv != wire_pktIdx){
			wire_check_oooFlag = 1;
		}
	}
	timeCycle = wire_timeCycle + 1;
	pktCount = wire_pktCount;

	check_oooFlag = wire_check_oooFlag;
	check_timeCycle = wire_timeCycle;
	check_pktCount = wire_pktCount;
	check_pktComFlag = wire_check_pktComFlag;
	check_pktComIdx = wire_check_pktComIdx;
}
