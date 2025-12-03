#include "utils.hpp"

var_winIdx winIdxPlusOne(
		var_winIdx wire_winIdx
){
	var_winIdx wire_winIdxNew;
	if(wire_winIdx == LEN_WIN - 1){
		wire_winIdxNew = 0;
	}
	else{
		wire_winIdxNew = wire_winIdx + 1;
	}
	return wire_winIdxNew;
}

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

var_pktIdx pktIdxPlusTwo(
		var_pktIdx wire_pktIdx
){
	var_pktIdx wire_pktIdxNew;
	if(wire_pktIdx == NUM_PKTIDX - 2){
		wire_pktIdxNew = 0;
	}
	else{
		wire_pktIdxNew = wire_pktIdx + 2;
	}
	return wire_pktIdxNew;
}

var_stallCycle stallCyclePlusOne(
		var_stallCycle wire_stallCycle,
		var_stallCycle ctrl_stallCycleNum
){
	var_stallCycle wire_stallCycleNew;
	if(wire_stallCycle == ctrl_stallCycleNum - 1){
		wire_stallCycleNew = 0;
	}
	else{
		wire_stallCycleNew = wire_stallCycle + 1;
	}
	return wire_stallCycleNew;
}

var_winIdx genOooIdx(
		var_pktIdx wire_pktIdx4Rcv,
		var_pktIdx wire_pktStart,
		var_winIdx wire_winStart
){
	var_winIdx wire_winIdxNew;
	ap_uint<48> wire_winIdxtmp;
	ap_uint<48> wire_winStart48b = wire_winStart;
	if(wire_pktIdx4Rcv < wire_pktStart){
		wire_winIdxtmp = wire_winStart48b + wire_pktIdx4Rcv + NUM_PKTIDX - wire_pktStart;
	}
	else{
		wire_winIdxtmp = wire_winStart48b + wire_pktIdx4Rcv - wire_pktStart;
	}
	if(wire_winIdxtmp >= LEN_WIN){
		wire_winIdxNew = wire_winIdxtmp - LEN_WIN;
	}
	return wire_winIdxNew;
}


//--------------------------------------

void slidingWin(
		hls::stream<var_pktIdx >& axis_pktIdx4Send_in,
		hls::stream<struct_cacheInfo >& axis_cacheInfo4NoStall_out,
		hls::stream<struct_cacheInfo >& axis_cacheInfo4Stall_out,

		hls::stream<var_pktIdx >& axis_pktIdx4Rcv_in,
		hls::stream<var_pktIdx >& axis_pktIdx4RRcv_in,
		hls::stream<var_pktIdx >& axis_pktIdx4RRcv_out,
		hls::stream<var_pktIdx >& axis_pktIdx4Rcv_out,

		var_stallCycle ctrl_stallCycleNum,

		var_winIdx& debug_winStart,
		var_winIdx& debug_freeSlot,
		var_pktIdx& debug_pktStart,
		var_stallCycle& debug_stallCycle,
		ap_uint<1>& debug_winMovCheckFlag,
		var_winIdx& debug_oooIdx
){

#pragma HLS INTERFACE axis register both port=axis_pktIdx4Send_in
#pragma HLS INTERFACE axis register both port=axis_cacheInfo4NoStall_out
#pragma HLS INTERFACE axis register both port=axis_cacheInfo4Stall_out
#pragma HLS INTERFACE axis register both port=axis_pktIdx4Rcv_in
#pragma HLS INTERFACE axis register both port=axis_pktIdx4RRcv_in
#pragma HLS INTERFACE axis register both port=axis_pktIdx4RRcv_out
#pragma HLS INTERFACE axis register both port=axis_pktIdx4Rcv_out
#pragma HLS INTERFACE ap_ctrl_none port=return

#pragma HLS INTERFACE ap_none register port=debug_winStart
#pragma HLS INTERFACE ap_none register port=debug_freeSlot
#pragma HLS INTERFACE ap_none register port=debug_pktStart
#pragma HLS INTERFACE ap_none register port=debug_stallCycle
#pragma HLS INTERFACE ap_none register port=debug_winMovCheckFlag
#pragma HLS INTERFACE ap_none register port=debug_oooIdx

#pragma HLS INTERFACE ap_stable register port=ctrl_stallCycleNum

#pragma HLS DATA_PACK variable=axis_cacheInfo4NoStall_out struct_level
#pragma HLS DATA_PACK variable=axis_cacheInfo4Stall_out struct_level

#pragma HLS PIPELINE II=1

	// // sim for no slidingwin
	// if(!axis_pktIdx4Send_in.empty()){
	// 	var_pktIdx wire_pktIdx = axis_pktIdx4Send_in.read();
	// 	struct_cacheInfo wire_cacheInfo;
	// 	wire_cacheInfo.pktIdx = wire_pktIdx;
	// 	wire_cacheInfo.winIdx = 0;
	// 	axis_cacheInfo4NoStall_out << wire_cacheInfo;
	// }

	// if(!axis_pktIdx4Rcv_in.empty()){
	// 	var_pktIdx wire_pktIdx = axis_pktIdx4Rcv_in.read();
	// 	axis_pktIdx4Rcv_out << wire_pktIdx;
	// }

	// if(ctrl_stallCycleNum == 0){
	// 	struct_cacheInfo wire_cacheInfo;
	// 	axis_cacheInfo4Stall_out << wire_cacheInfo;
	// 	if(!axis_pktIdx4RRcv_in.empty()){
	// 		var_pktIdx wire_pktIdx = axis_pktIdx4RRcv_in.read();
	// 		axis_pktIdx4RRcv_out << wire_pktIdx;
	// 	}
	// 	debug_winStart = 0;
	// 	debug_freeSlot = 0;
	// 	debug_pktStart = 0;
	// 	debug_stallCycle = 0;
	// 	debug_winMovCheckFlag = 0;
	// 	debug_oooIdx = 0;
	// }


	static ap_uint<1> slidingWin[LEN_WIN];
	static var_winIdx winStart = 0;
	static var_winIdx freeSlot = 0;
	static ap_uint<2> winStatus = WINSTATUS_NOTFULL;
	static var_pktIdx pktStart = 0;
	static var_pktIdx pktEnd = 0;
	static ap_uint<1> winMovCheckFlag = 0;
	static var_stallCycle stallCycle = 0;
	static ap_uint<1> winMovFlag = 0;

	static ap_uint<1> subtleFlag_0 = 0;
	static var_pktIdx subtlePktIdx_0 = 0;
	static ap_uint<1> subtleFlag_1 = 0;
	static var_pktIdx subtlePktIdx_1 = 0;

#pragma HLS reset variable=slidingWin
#pragma HLS reset variable=winStart
#pragma HLS reset variable=freeSlot
#pragma HLS reset variable=winStatus
#pragma HLS reset variable=pktStart
#pragma HLS reset variable=pktEnd
#pragma HLS reset variable=winMovCheckFlag
#pragma HLS reset variable=stallCycle
#pragma HLS reset variable=winMovFlag

#pragma HLS reset variable=subtleFlag_0
#pragma HLS reset variable=subtlePktIdx_0
#pragma HLS reset variable=subtleFlag_1
#pragma HLS reset variable=subtlePktIdx_1

#pragma HLS ARRAY_PARTITION variable=slidingWin complete dim=1

	var_winIdx wire_freeSlot = freeSlot;
	var_winIdx wire_freeSlotPlusOne = winIdxPlusOne(wire_freeSlot);
	var_pktIdx wire_pktStart = pktStart;
	var_pktIdx wire_pktStartPlusOne = pktIdxPlusOne(wire_pktStart);
	var_pktIdx wire_pktStartPlusTwo = pktIdxPlusTwo(wire_pktStart);
	var_pktIdx wire_pktEnd = pktEnd;
	var_pktIdx wire_pktEndPlusOne = pktIdxPlusOne(wire_pktEnd);
	var_winIdx wire_winStart = winStart;
	var_winIdx wire_winStartPlusOne = winIdxPlusOne(wire_winStart);

	debug_winStart = wire_winStart;
	debug_freeSlot = wire_freeSlot;
	debug_pktStart = wire_pktStart;
	debug_stallCycle = stallCycle;

	if(winStatus == WINSTATUS_NOTFULL){
		if(!axis_pktIdx4Send_in.empty()){
			var_pktIdx wire_pktIdx4Send = axis_pktIdx4Send_in.read();

			struct_cacheInfo wire_cacheInfo;
			wire_cacheInfo.pktIdx = wire_pktIdx4Send;
			wire_cacheInfo.winIdx = wire_freeSlot;
			axis_cacheInfo4NoStall_out << wire_cacheInfo;

			freeSlot = wire_freeSlotPlusOne;
			pktEnd = wire_pktEndPlusOne;

			if(wire_freeSlotPlusOne == wire_winStart){ //���������full,��û�£�����������
				winStatus = WINSTATUS_FULL;
			}
		}
	}
	else{
		if(winMovFlag == 1){
			if(!axis_pktIdx4Send_in.empty()){
				var_pktIdx wire_pktIdx4Send = axis_pktIdx4Send_in.read();

				struct_cacheInfo wire_cacheInfo;
				wire_cacheInfo.pktIdx = wire_pktIdx4Send;
				wire_cacheInfo.winIdx = wire_freeSlot;
				axis_cacheInfo4NoStall_out << wire_cacheInfo;

				freeSlot = wire_freeSlotPlusOne;
				pktEnd = wire_pktEndPlusOne;
			}
			else{
				winStatus = WINSTATUS_NOTFULL;
			}
		}
		else{
			if(wire_freeSlot != wire_winStart){
				winStatus = WINSTATUS_NOTFULL;
			}
		}
	}
//----------------------------------
	ap_uint<1> wire_winMovCheckFlag = winMovCheckFlag;
	var_stallCycle wire_stallCycle = stallCycle;
	debug_winMovCheckFlag = wire_winMovCheckFlag;

	if(wire_winMovCheckFlag == 0){
		ap_uint<1> rcvFlag = 0;
		var_pktIdx wire_pktIdx4Rcv = 0;
		if(!axis_pktIdx4Rcv_in.empty()){
			wire_pktIdx4Rcv = axis_pktIdx4Rcv_in.read();
			rcvFlag = 1;
		}
		ap_uint<1> rRcvFlag = 0;
		var_pktIdx wire_pktIdx4RRcv = 0;
		if(subtleFlag_0 == 1){
			wire_pktIdx4RRcv = subtlePktIdx_0;
			rRcvFlag = 1;
			subtleFlag_0 = 0;
		}
		else if(subtleFlag_1 == 1){
			wire_pktIdx4RRcv = subtlePktIdx_1;
			rRcvFlag = 1;
			subtleFlag_1 = 0;
		}
		else if(!axis_pktIdx4RRcv_in.empty()){
			wire_pktIdx4RRcv = axis_pktIdx4RRcv_in.read();
			rRcvFlag = 1;
		}
		//-------------------------
		ap_uint<1> wire_pktStartHitFlag = 0;
		ap_uint<1> wire_oooFlag = 0;
		var_pktIdx wire_oooPktIdx = 0;
		if(rcvFlag == 1 && rRcvFlag == 1){
			wire_oooFlag = 1;
			if(wire_pktIdx4Rcv == wire_pktStart){
				wire_oooPktIdx = wire_pktIdx4RRcv;
				wire_pktStartHitFlag = 1;
			}
			else if(wire_pktIdx4RRcv == wire_pktStart){
				wire_oooPktIdx = wire_pktIdx4Rcv;
				wire_pktStartHitFlag = 1;
			}
			else{
				if(wire_pktIdx4Rcv < wire_pktIdx4RRcv){
					wire_oooPktIdx = wire_pktIdx4Rcv;
					axis_pktIdx4RRcv_out << wire_pktIdx4RRcv;
				}
				else{
					wire_oooPktIdx = wire_pktIdx4RRcv;
					axis_pktIdx4RRcv_out << wire_pktIdx4Rcv;
				}
			}
			axis_pktIdx4Rcv_out << wire_pktIdx4Rcv;
		}
		else if(rcvFlag == 1){
			if(wire_pktIdx4Rcv == wire_pktStart){
				wire_pktStartHitFlag = 1;
			}
			else{
				wire_oooPktIdx = wire_pktIdx4Rcv;
				wire_oooFlag = 1;
			}
			axis_pktIdx4Rcv_out << wire_pktIdx4Rcv;
		}
		else if(rRcvFlag == 1){
			if(wire_pktIdx4RRcv == wire_pktStart){
				wire_pktStartHitFlag = 1;
			}
			else{
				wire_oooPktIdx = wire_pktIdx4RRcv;
				wire_oooFlag = 1;
			}
		}
		//-------------------------
		if(wire_pktStartHitFlag == 1){
			pktStart = wire_pktStartPlusOne;
			winStart = wire_winStartPlusOne;
			winMovFlag = 1;
			if(slidingWin[wire_winStartPlusOne] == 1){
				winMovCheckFlag = 1;
			}
			stallCycle = 0;
		}
		else{
			stallCycle = stallCyclePlusOne(wire_stallCycle, ctrl_stallCycleNum);
			ap_uint<1> wire_flag = ((wire_stallCycle == ctrl_stallCycleNum - 1) && ((wire_freeSlot != wire_winStart) || ((wire_freeSlot == wire_winStart) && (winStatus == WINSTATUS_FULL))));
			if(wire_flag){
				struct_cacheInfo wire_cacheInfo;
				wire_cacheInfo.pktIdx = wire_pktStart;
				wire_cacheInfo.winIdx = wire_winStart;
				axis_cacheInfo4Stall_out << wire_cacheInfo;
			}
		}
		//-------------------------
		if(wire_oooFlag == 1){
			ap_uint<1> wire_flag_0 = (wire_pktStart < wire_oooPktIdx) && (wire_oooPktIdx <= wire_pktEnd);
			ap_uint<1> wire_flag_1 = (wire_pktStart > wire_pktEnd) && ((wire_pktStart < wire_oooPktIdx) || (wire_oooPktIdx <= wire_pktEnd));
			if(wire_flag_0 || wire_flag_1){
				var_winIdx oooIdx = genOooIdx(wire_oooPktIdx, wire_pktStart, wire_winStart);
				debug_oooIdx = oooIdx;
				slidingWin[oooIdx] = 1;
			}
		}
	}
	else{
		winMovFlag = 1;
		pktStart = wire_pktStartPlusOne;
		winStart = wire_winStartPlusOne;

		ap_uint<1> jumpFlag = 0;
		if(slidingWin[wire_winStartPlusOne] == 0){
			winMovCheckFlag = 0;
			jumpFlag = 1;
		}
		slidingWin[wire_winStart] = 0;

		if(!axis_pktIdx4Rcv_in.empty()){
			var_pktIdx wire_pktIdx4Rcv = axis_pktIdx4Rcv_in.read();

			if(wire_pktIdx4Rcv == wire_pktStartPlusOne){
				subtleFlag_0 = 1;
				subtlePktIdx_0 = wire_pktIdx4Rcv;
			}
			else if(wire_pktIdx4Rcv == wire_pktStartPlusTwo && jumpFlag == 1){
				subtleFlag_1 = 1;
				subtlePktIdx_1 = wire_pktIdx4Rcv;
			}
			else{
				ap_uint<1> wire_flag_0 = (wire_pktStart < wire_pktIdx4Rcv) && (wire_pktIdx4Rcv <= wire_pktEnd);
				ap_uint<1> wire_flag_1 = (wire_pktStart > wire_pktEnd) && ((wire_pktStart < wire_pktIdx4Rcv) || (wire_pktIdx4Rcv <= wire_pktEnd));
				if(wire_flag_0 || wire_flag_1){
					axis_pktIdx4RRcv_out << wire_pktIdx4Rcv;
				}
			}
			axis_pktIdx4Rcv_out << wire_pktIdx4Rcv;
		}
	}
}

