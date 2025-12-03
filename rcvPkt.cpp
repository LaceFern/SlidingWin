#include "utils.hpp"

//void rcvPkt(
//		hls::stream<struct_pkt >& axis_pkt4Rcv_in,
//		hls::stream<var_pktIdx >& axis_pktIdx4Rcv_out
//){
//
//#pragma HLS INTERFACE axis register both port=axis_pkt4Rcv_in
//#pragma HLS INTERFACE axis register both port=axis_pktIdx4Rcv_out
//#pragma HLS INTERFACE ap_ctrl_none port=return
//
//#pragma HLS DATA_PACK variable=axis_pkt4Rcv_in struct_level
//#pragma HLS PIPELINE II=1
//
//	if(!axis_pkt4Rcv_in.empty()){
//		struct_pkt wire_pkt = axis_pkt4Rcv_in.read();
//		var_pktIdx wire_pktIdx = wire_pkt.index;
//		axis_pktIdx4Rcv_out << wire_pktIdx;
//	}
//}


//void rcvPkt(
//		hls::stream<struct_pkt >& axis_pkt4Rcv_in,
//		hls::stream<var_pktIdx >& axis_pktIdx4Rcv_out
//){
//
//#pragma HLS INTERFACE axis register both port=axis_pkt4Rcv_in
//#pragma HLS INTERFACE axis register both port=axis_pktIdx4Rcv_out
//#pragma HLS INTERFACE ap_ctrl_none port=return
//
//#pragma HLS PIPELINE II=1
//
//	static ap_uint<1> pktEnd = 1;
//	static ap_uint<32> pktSegCount = 0;
//#pragma HLS reset variable=pktEnd
//#pragma HLS reset variable=pktSegCount
//
//	if(pktEnd == 1){
//		if(!axis_pkt4Rcv_in.empty()){
//			struct_pkt wire_pkt = axis_pkt4Rcv_in.read();
//			var_pktIdx wire_pktIdx = wire_pkt.data(511, 480);
//			axis_pktIdx4Rcv_out << wire_pktIdx;
//
//			pktEnd = 0;
//			pktSegCount = 1;
//		}
//	}
//	else{
//		if(!axis_pkt4Rcv_in.empty()){
//			struct_pkt wire_pkt = axis_pkt4Rcv_in.read();
//
//			ap_uint<32> wire_pktSegCountPlusOne = pktSegCount + 1;
//			pktSegCount = wire_pktSegCountPlusOne;
//
//			if(wire_pktSegCountPlusOne == 3){
//				pktEnd = 1;
//			}
//		}
//	}
//}

void rcvPkt(
		hls::stream<struct_pkt >& axis_pkt4Rcv_in,
		hls::stream<var_pktIdx >& axis_pktIdx4Rcv_out,
		ap_uint<8>& ctrl_pktSegNum
){

#pragma HLS INTERFACE axis register both port=axis_pkt4Rcv_in
#pragma HLS INTERFACE axis register both port=axis_pktIdx4Rcv_out
#pragma HLS INTERFACE ap_ctrl_none port=return
#pragma HLS INTERFACE ap_stable register port=ctrl_pktSegNum

#pragma HLS PIPELINE II=1

	static ap_uint<1> pktEndFlag = 1;
	static ap_uint<8> pktSegCount = 0;
#pragma HLS reset variable=pktEndFlag
#pragma HLS reset variable=pktSegCount

	if(pktEndFlag == 1){
		if(!axis_pkt4Rcv_in.empty()){
			struct_pkt wire_pkt = axis_pkt4Rcv_in.read();
			var_pktIdx wire_pktIdx = wire_pkt.data(511, 480);
			axis_pktIdx4Rcv_out << wire_pktIdx;

			if(ctrl_pktSegNum != 1){
				pktSegCount = 1;
				pktEndFlag = 0;
			}
		}
	}
	else{
		if(!axis_pkt4Rcv_in.empty()){
			struct_pkt wire_pkt = axis_pkt4Rcv_in.read();
			ap_uint<8> wire_pktSegCount = pktSegCount + 1;
			pktSegCount = wire_pktSegCount;
			if(ctrl_pktSegNum == wire_pktSegCount){
				pktEndFlag = 1;
			}
		}
	}
}
