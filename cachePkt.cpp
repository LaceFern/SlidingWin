#include "utils.hpp"

void cachePkt(
		hls::stream<struct_cacheInfo >& axis_cacheInfo4NoStall_in,
		hls::stream<struct_cacheInfo >& axis_cacheInfo4Stall_in,

		hls::stream<var_pktIdx >& axis_pktIdx4NoStall_out,
		hls::stream<var_pktIdx >& axis_pktIdx4Stall_out,
		hls::stream<var_pktSeg >& axis_pktSeg4NoStall_out,
		hls::stream<var_pktSeg >& axis_pktSeg4Stall_out,

		hls::stream<struct_axi_aw>&	axis_aw_out,
		hls::stream<struct_axi_w>&	axis_w_out,
		hls::stream<struct_axi_ar>&	axis_ar_out,
		hls::stream<struct_axi_r>&	axis_r_in,
		ap_uint<8>& ctrl_pktSegNum
){

#pragma HLS INTERFACE axis register both port=axis_cacheInfo4NoStall_in
#pragma HLS INTERFACE axis register both port=axis_cacheInfo4Stall_in
#pragma HLS INTERFACE axis register both port=axis_pktIdx4NoStall_out
#pragma HLS INTERFACE axis register both port=axis_pktIdx4Stall_out
#pragma HLS INTERFACE axis register both port=axis_pktSeg4NoStall_out
#pragma HLS INTERFACE axis register both port=axis_pktSeg4Stall_out
#pragma HLS INTERFACE axis register both port=axis_aw_out
#pragma HLS INTERFACE axis register both port=axis_w_out
#pragma HLS INTERFACE axis register both port=axis_ar_out
#pragma HLS INTERFACE axis register both port=axis_r_in
#pragma HLS INTERFACE ap_stable register port=ctrl_pktSegNum
#pragma HLS INTERFACE ap_ctrl_none port=return

#pragma HLS DATA_PACK variable=axis_cacheInfo4NoStall_in struct_level
#pragma HLS DATA_PACK variable=axis_cacheInfo4Stall_in struct_level
#pragma HLS DATA_PACK variable=axis_aw_out struct_level
#pragma HLS DATA_PACK variable=axis_w_out struct_level
#pragma HLS DATA_PACK variable=axis_ar_out struct_level
#pragma HLS DATA_PACK variable=axis_r_in struct_level

#pragma HLS PIPELINE II=1


	static ap_uint<1> pktEndFlag = 1;
	static ap_uint<8> pktSegCount = 0;
#pragma HLS reset variable=pktEndFlag
#pragma HLS reset variable=pktSegCount

	if(pktEndFlag == 1){
		if(!axis_cacheInfo4Stall_in.empty()){
			struct_cacheInfo wire_cacheInfo = axis_cacheInfo4Stall_in.read();
			axis_pktIdx4Stall_out << wire_cacheInfo.pktIdx;
		}
		else if(!axis_cacheInfo4NoStall_in.empty()){
			struct_cacheInfo wire_cacheInfo = axis_cacheInfo4NoStall_in.read();
			axis_pktIdx4NoStall_out << wire_cacheInfo.pktIdx;

			var_pktSeg wire_pktSeg;
			wire_pktSeg(511, 480) = wire_cacheInfo.pktIdx;
			wire_pktSeg(479, 0) = 0;
			axis_pktSeg4NoStall_out << wire_pktSeg;

			if(ctrl_pktSegNum == 1){
			}
			else{
				pktEndFlag = 0;
				pktSegCount = 1;
			}
		}
	}
	else{
		ap_uint<8> wire_pktSegCount = pktSegCount + 1;
		pktSegCount = wire_pktSegCount;
		if(ctrl_pktSegNum == wire_pktSegCount){
			pktEndFlag = 1;
		}
		else{
		}
		axis_pktSeg4NoStall_out << 0;
	}

	if(!axis_r_in.empty() && ctrl_pktSegNum == 0){
		struct_axi_r wire_r = axis_r_in.read();
		axis_pktSeg4Stall_out << wire_r.rdata;
		struct_axi_aw wire_aw;
		struct_axi_w wire_w;
		struct_axi_ar wire_ar;
		axis_aw_out << wire_aw;
		axis_w_out << wire_w;
		axis_ar_out << wire_ar;
	}


//	static ap_uint<1> pktEndFlag = 1;
//	static ap_uint<8> pktSegCount = 0;
//#pragma HLS reset variable=pktEndFlag
//#pragma HLS reset variable=pktSegCount
//
//	if(pktEndFlag == 1){
//		if(!axis_cacheInfo4Stall_in.empty()){
//			struct_cacheInfo wire_cacheInfo = axis_cacheInfo4Stall_in.read();
//			axis_pktIdx4Stall_out << wire_cacheInfo.pktIdx;
//
//			ap_uint<34> wire_winIdx = wire_cacheInfo.winIdx;
//			ap_uint<34> addrStart = wire_winIdx * (ctrl_pktSegNum << 6);
//
//			struct_axi_ar wire_ar;
//			wire_ar.araddr = addrStart;
//			wire_ar.arburst = 1;
//			wire_ar.arcache = 0;
//			wire_ar.arid = 0;
//			wire_ar.arlen = ctrl_pktSegNum - 1;
//			wire_ar.arlock = 0;
//			wire_ar.arprot = 0;
//			wire_ar.arqos = 0;
//			wire_ar.arsize = 6;
//			axis_ar_out << wire_ar;
//		}
//		else if(!axis_cacheInfo4NoStall_in.empty()){
//			struct_cacheInfo wire_cacheInfo = axis_cacheInfo4NoStall_in.read();
//			axis_pktIdx4NoStall_out << wire_cacheInfo.pktIdx;
//
//			var_pktSeg wire_pktSeg;
//			wire_pktSeg(511, 480) = wire_cacheInfo.pktIdx;
//			wire_pktSeg(479, 0) = 0;
//			axis_pktSeg4NoStall_out << wire_pktSeg;
//
//			ap_uint<34> wire_winIdx = wire_cacheInfo.winIdx;
//			ap_uint<34> addrStart = wire_winIdx * (ctrl_pktSegNum << 6);
//
//			struct_axi_aw wire_aw;
//			wire_aw.awaddr = addrStart;
//			wire_aw.awburst = 1;
//			wire_aw.awcache = 0;
//			wire_aw.awid = 0;
//			wire_aw.awlen = ctrl_pktSegNum - 1;
//			wire_aw.awlock = 0;
//			wire_aw.awprot = 0;
//			wire_aw.awqos = 0;
//			wire_aw.awsize = 6;
//			axis_aw_out << wire_aw;
//
//			struct_axi_w wire_w;
//			wire_w.wdata = wire_pktSeg;
//			wire_w.wstrb = 0xffffffffffffffff;
//			if(ctrl_pktSegNum == 1){
//				wire_w.wlast = 1;
//			}
//			else{
//				wire_w.wlast = 0;
//				pktEndFlag = 0;
//				pktSegCount = 1;
//			}
//			axis_w_out << wire_w;
//		}
//	}
//	else{
//		struct_axi_w wire_w;
//		wire_w.wdata = 0;
//		wire_w.wstrb = 0xffffffffffffffff;
//		ap_uint<8> wire_pktSegCount = pktSegCount + 1;
//		pktSegCount = wire_pktSegCount;
//		if(ctrl_pktSegNum == wire_pktSegCount){
//			wire_w.wlast = 1;
//			pktEndFlag = 1;
//		}
//		else{
//			wire_w.wlast = 0;
//		}
//		axis_w_out << wire_w;
//		axis_pktSeg4NoStall_out << 0;
//	}
//
//	if(!axis_r_in.empty()){
//		struct_axi_r wire_r = axis_r_in.read();
//		axis_pktSeg4Stall_out << wire_r.rdata;
//	}
}
