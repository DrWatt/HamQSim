#include <iostream>
#include "hamqsim.h"

int conditionalNegate(int x, bool negate) {
    int mask = -static_cast<int>(negate); // 0xFFFFFFFF if true, 0x00000000 if false
    return (x ^ mask) - mask;
}
void swap(int &a, int &b) {
    if (&a != &b) {   // prevent self-swap issue
        a ^= b;
        b ^= a;
        a ^= b;
    }
}
ap_uint<32> ap_xor(ap_uint<32> a) {
	#pragma HLS INLINE
    return a ^ 0xF0F0F0F0;
}

ap_uint<32> ap_and(ap_uint<32> a) {
	#pragma HLS INLINE
    return a & 0xF0F0F0F0;
}

ap_uint<32> ap_or(ap_uint<32> a) {
	#pragma HLS INLINE
    return a | 0xF0F0F0F0;
}


void Ham_simulator(
	ap_uint<32> n_qubits,
    ap_uint<BUS_WIDTH>* input_vector,
	ap_uint<BUS_WIDTH>* output_vector,
	ap_uint<2>* hamiltonian
) {
	#pragma HLS INTERFACE m_axi port=input_vector  offset=slave bundle=gmem0
	#pragma HLS INTERFACE m_axi port=output_vector  offset=slave bundle=gmem1
	#pragma HLS INTERFACE m_axi port=hamiltonian  offset=slave bundle=gmem2

    // #pragma HLS ARRAY_RESHAPE variable=input_vector complete dim=0
	//#pragma HLS ARRAY_PARTITION variable=input_vector complete dim=0
    //#pragma HLS ARRAY_PARTITION variable=output_vector complete dim=0
	#pragma HLS INTERFACE s_axilite port=input_vector  bundle=control
	#pragma HLS INTERFACE s_axilite port=output_vector  bundle=control
	#pragma HLS INTERFACE s_axilite port=hamiltonian  bundle=control
	#pragma HLS INTERFACE s_axilite port=n_qubits   bundle=control
    #pragma HLS INTERFACE s_axilite port=return bundle=control

	#pragma HLS INTERFACE ap_ctrl_none port=return
    // #pragma HLS PIPELINE

	ap_uint<32> temp[N_INPUT];
	ap_uint<32> in_temp[N_INPUT];
	ap_uint<2> h_temp[N_INPUT];
	#pragma HLS ARRAY_PARTITION variable=temp complete
	#pragma HLS ARRAY_PARTITION variable=in_temp complete
	#pragma HLS ARRAY_PARTITION variable=h_temp complete

	for (int i = 0; i < N_INPUT; ++i){
		#pragma HLS PIPELINE II=2
		int word_index   = i / INT_PER_BURST;
		int element_index = i % INT_PER_BURST;
		in_temp[i] = input_vector[word_index].range(32*(element_index+1)-1, 32*element_index);
		h_temp[i] = hamiltonian[i];
		if (i==n_qubits) break;
	}



	for (int j = 0; j < N_INPUT; ++j){
		//#pragma HLS PIPELINE II=2
		#pragma HLS UNROLL
		int word_index   = j / INT_PER_BURST;
		int element_index = j % INT_PER_BURST;

		ap_uint<32> val   = in_temp[j];
		//ap_uint<32> result;
		switch (h_temp[j]) {
		case 0: temp[j] = ap_xor(val); break;
		case 1: temp[j] = ap_or(val); break;
		case 2: temp[j] = ap_and(val); break;
		case 3: temp[j] = ap_and(val); break;
		default: temp[j] = val;
		}

		// Write partial result to output vector
		//int out_index    = (j) / INT_PER_BURST;
		//int out_element  = (j) % INT_PER_BURST;
		//output_vector[out_index].range(32*(out_element+1)-1, 32*out_element) = result;
		if (j==n_qubits) break;
	}
		//std::cout << '\n';
	for (int i = 0; i < N_INPUT; ++i){
		#pragma HLS PIPELINE II=16
		int word_index   = i / INT_PER_BURST;
		int element_index = i % INT_PER_BURST;
		output_vector[word_index].range(32*(element_index+1)-1, 32*element_index) = temp[i];
		if (i==n_qubits) break;
	}
}
