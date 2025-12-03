#include "utils.hpp"

//void sendPkt(
//		hls::stream<var_pktIdx >& axis_pktIdx4Send_in,
//		hls::stream<var_pktIdx >& axis_pktIdx4Stall_in,
//
//		hls::stream<struct_pkt >& axis_pkt4Send_out
//){
//
//#pragma HLS INTERFACE axis register both port=axis_pktIdx4Send_in
//#pragma HLS INTERFACE axis register both port=axis_pktIdx4Stall_in
//#pragma HLS INTERFACE axis register both port=axis_pkt4Send_out
//#pragma HLS INTERFACE ap_ctrl_none port=return
//
//#pragma HLS DATA_PACK variable=axis_pkt4Send_out struct_level
//#pragma HLS PIPELINE II=1
//
//	if(!axis_pktIdx4Stall_in.empty()){
//		var_pktIdx wire_pktIdx = axis_pktIdx4Stall_in.read();
//		struct_pkt wire_pkt;
//		wire_pkt.index = wire_pktIdx;
//		wire_pkt._pad = 0;
//		wire_pkt.bitmap = 0;
//		for(ap_uint<32> i = 0; i < 8; i++){
//			wire_pkt.value[i] = 7 - i;
//		}
//		axis_pkt4Send_out << wire_pkt;
//	}
//	else if(!axis_pktIdx4Send_in.empty()){
//		var_pktIdx wire_pktIdx = axis_pktIdx4Send_in.read();
//		struct_pkt wire_pkt;
//		wire_pkt.index = wire_pktIdx;
//		wire_pkt._pad = 0;
//		wire_pkt.bitmap = 0;
//		for(ap_uint<32> i = 0; i < 8; i++){
//			wire_pkt.value[i] = 7 - i;
//		}
//		axis_pkt4Send_out << wire_pkt;
//	}
//
//}


//void sendPkt(
//		hls::stream<var_pktIdx >& axis_pktIdx4Send_in,
//		hls::stream<var_pktIdx >& axis_pktIdx4Stall_in,
//
//		hls::stream<struct_pkt >& axis_pkt4Send_out
//){
//
//#pragma HLS INTERFACE axis register both port=axis_pktIdx4Send_in
//#pragma HLS INTERFACE axis register both port=axis_pktIdx4Stall_in
//#pragma HLS INTERFACE axis register both port=axis_pkt4Send_out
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
//		ap_uint<1> wire_idxComFlag = 0;
//		var_pktIdx wire_pktIdx = 0;
//
//		if(!axis_pktIdx4Stall_in.empty()){
//			wire_pktIdx = axis_pktIdx4Stall_in.read();
//			wire_idxComFlag = 1;
//		}
//		else if(!axis_pktIdx4Send_in.empty()){
//			wire_pktIdx = axis_pktIdx4Send_in.read();
//			wire_idxComFlag = 1;
//		}
//
//		if(wire_idxComFlag == 1){
//			struct_pkt wire_pkt;
//			wire_pkt.data(511, 480) = wire_pktIdx;
//			wire_pkt.data(479, 0) = 0;
//			wire_pkt.keep = 0xffffffffffffffff;
//			wire_pkt.last = 0;
//			axis_pkt4Send_out << wire_pkt;
//
//			pktEnd = 0;
//			pktSegCount = 1;
//		}
//	}
//	else{
//		struct_pkt wire_pkt;
//		for(ap_uint<32> i = 0; i < 16; i++){
//			wire_pkt.data((511 - i * 32), (511 - i * 32 - 31)) = i;
//		}
//		wire_pkt.keep = 0xffffffffffffffff;
//		wire_pkt.last = 1;
//		axis_pkt4Send_out << wire_pkt;
//
//		ap_uint<32> wire_pktSegCountPlusOne = pktSegCount + 1;
//		pktSegCount = wire_pktSegCountPlusOne;
//
//		if(wire_pktSegCountPlusOne == 3){
//			pktEnd = 1;
//		}
//	}
//}


void sendPkt(
		hls::stream<var_pktIdx >& axis_pktIdx4NoStall_in,
		hls::stream<var_pktIdx >& axis_pktIdx4Stall_in,
		hls::stream<var_pktSeg >& axis_pktSeg4NoStall_in,
		hls::stream<var_pktSeg >& axis_pktSeg4Stall_in,

		hls::stream<struct_pkt >& axis_pkt4Send_out,

		ap_uint<8>& ctrl_pktSegNum
){

#pragma HLS INTERFACE axis register both port=axis_pktIdx4NoStall_in
#pragma HLS INTERFACE axis register both port=axis_pktIdx4Stall_in
#pragma HLS INTERFACE axis register both port=axis_pktSeg4NoStall_in
#pragma HLS INTERFACE axis register both port=axis_pktSeg4Stall_in
#pragma HLS INTERFACE axis register both port=axis_pkt4Send_out
#pragma HLS INTERFACE ap_stable register port=ctrl_pktSegNum
#pragma HLS INTERFACE ap_ctrl_none port=return

#pragma HLS PIPELINE II=1

	static ap_uint<1> pktEndFlag = 1;
	static ap_uint<8> pktSegCount = 0;
	static ap_uint<1> stallFlag = 0;
#pragma HLS reset variable=pktEndFlag
#pragma HLS reset variable=pktSegCount
#pragma HLS reset variable=stallFlag

	if(pktEndFlag == 1){
		if(!axis_pktIdx4Stall_in.empty()){
			var_pktIdx wire_pktIdx = axis_pktIdx4Stall_in.read();

			if(!axis_pktSeg4Stall_in.empty()){
				var_pktSeg wire_pktSeg = axis_pktSeg4Stall_in.read();

				struct_pkt wire_pkt;
				wire_pkt.data = wire_pktSeg;
				wire_pkt.keep = 0xffffffffffffffff;
				if(ctrl_pktSegNum != 1){
					wire_pkt.last = 0;
					pktSegCount = 1;
					pktEndFlag = 0;
					stallFlag = 1;
				}
				else{
					wire_pkt.last = 1;
				}
				axis_pkt4Send_out << wire_pkt;
			}
			else{
				pktSegCount = 0;
				pktEndFlag = 0;
				stallFlag = 1;
			}
		}
		else if(!axis_pktIdx4NoStall_in.empty()){
			var_pktIdx wire_pktIdx = axis_pktIdx4NoStall_in.read();

			if(!axis_pktSeg4NoStall_in.empty()){
				var_pktSeg wire_pktSeg = axis_pktSeg4NoStall_in.read();

				struct_pkt wire_pkt;
				wire_pkt.data = wire_pktSeg;
				wire_pkt.keep = 0xffffffffffffffff;
				if(ctrl_pktSegNum != 1){
					wire_pkt.last = 0;
					pktSegCount = 1;
					pktEndFlag = 0;
					stallFlag = 0;
				}
				else{
					wire_pkt.last = 1;
				}
				axis_pkt4Send_out << wire_pkt;
			}
			else{
				pktSegCount = 0;
				pktEndFlag = 0;
				stallFlag = 0;
			}
		}
	}
	else{
		if(stallFlag == 1){
			if(!axis_pktSeg4Stall_in.empty()){
				var_pktSeg wire_pktSeg = axis_pktSeg4Stall_in.read();

				struct_pkt wire_pkt;
				wire_pkt.data = wire_pktSeg;
				wire_pkt.keep = 0xffffffffffffffff;

				ap_uint<8> wire_pktSegCount = pktSegCount + 1;
				pktSegCount = wire_pktSegCount;
				if(ctrl_pktSegNum == wire_pktSegCount){
					wire_pkt.last = 1;
					pktEndFlag = 1;
				}
				else{
					wire_pkt.last = 0;
				}
				axis_pkt4Send_out << wire_pkt;
			}
		}
		else{
			if(!axis_pktSeg4NoStall_in.empty()){
				var_pktSeg wire_pktSeg = axis_pktSeg4NoStall_in.read();

				struct_pkt wire_pkt;
				wire_pkt.data = wire_pktSeg;
				wire_pkt.keep = 0xffffffffffffffff;

				ap_uint<8> wire_pktSegCount = pktSegCount + 1;
				pktSegCount = wire_pktSegCount;
				if(ctrl_pktSegNum == wire_pktSegCount){
					wire_pkt.last = 1;
					pktEndFlag = 1;
				}
				else{
					wire_pkt.last = 0;
				}
				axis_pkt4Send_out << wire_pkt;
			}
		}
	}
}
