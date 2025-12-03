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

void genPktIdx(
		hls::stream<var_pktIdx >& axis_pktIdx4Send_out,
		ap_uint<64> ctrl_ii
){
#pragma HLS INTERFACE axis register both port=axis_pktIdx4Send_out
#pragma HLS INTERFACE ap_stable register port=ctrl_ii
#pragma HLS INTERFACE ap_ctrl_none port=return

#pragma HLS PIPELINE II=1

	static var_pktIdx pktIdx = 0;
#pragma HLS reset variable=pktIdx

	static ap_uint<64> ii = 0;
#pragma HLS reset variable=ii

	if(ii == ctrl_ii - 1){
		var_pktIdx wire_pktIdx = pktIdx;
		pktIdx = pktIdxPlusOne(wire_pktIdx);

		axis_pktIdx4Send_out << wire_pktIdx;
		ii = 0;
	}
	else{
		ii++;
	}
}
