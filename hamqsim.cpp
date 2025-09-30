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
// Type alias for readability
using op_func_t = ap_uint<32>(*)(ap_uint<32>);

/*template<int N>
	struct TempScalars {
	    ap_uint<32> data[N];

	    TempScalars() {
	        #pragma HLS ARRAY_PARTITION variable=data complete dim=1
	        for (int i = 0; i < N; i++) {
	            #pragma HLS UNROLL
	            data[i] = 0;
	        }
	    }

	    inline ap_uint<32>& operator[](int idx) {
	        return data[idx];
	    }
	};
*/
void Ham_simulator(
	ap_uint<32> n_qubits,
    ap_uint<BUS_WIDTH>* input_vector,
	ap_uint<BUS_WIDTH>* output_vector,
	ap_uint<32> n_hterms,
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
	#pragma HLS INTERFACE s_axilite port=n_hterms   bundle=control
    #pragma HLS INTERFACE s_axilite port=return bundle=control

	#pragma HLS INTERFACE ap_ctrl_none port=return
    // #pragma HLS PIPELINE
	//op_func_t operations[(int)n_hterms][(int)n_qubits];
	/*for (int i = 0; i < n_hterms; ++i){
		#pragma HLS PIPELINE II=1
		for (int j = 0; j < n_qubits; ++j){
			if(hamiltonian[j + i*n_qubits] == 0){
				operations[i][j] = &ap_xor;
			}
			else if(hamiltonian[j + i*n_qubits] == 1){
				operations[i][j] = &ap_or;
			}
			if(hamiltonian[j + i*n_qubits] == 2){
				operations[i][j] = &ap_and;
			}
			else if(hamiltonian[j + i*n_qubits] == 3){
				operations[i][j] = &ap_and;
			}
		}
	}*/




	//ap_uint<32> temp_vect[MAX_SIZE] = {0};
	//#pragma HLS ARRAY_PARTITION variable=temp_vect complete dim=1

	//TempScalars<MAX_SIZE> temp_vect;


	//for (int k = 0; k < n_qubits; ++k){
	//	temp_vect[k] = (ap_uint<32>)0;
	//}
	//printf("n_qubits=%u, n_hterms=%u\n", (unsigned)n_qubits, (unsigned)n_hterms);
	for (int i = 0; i < n_hterms; ++i){
		#pragma HLS PIPELINE II=1
		//std::cout << "temp_vect results\n";
		for (int j = 0; j < n_qubits; ++j){
			//#pragma HLS PIPELINE II=2

			int word_index   = j / INT_PER_BURST;
			int element_index = j % INT_PER_BURST;

			ap_uint<32> val   = input_vector[word_index].range(32*(element_index+1)-1, 32*element_index);
			ap_uint<32> result;
			switch (hamiltonian[j + i*n_qubits]) {
			case 0: result = ap_xor(val); break;
			case 1: result = ap_or(val); break;
			case 2: result = ap_and(val); break;
			case 3: result = ap_and(val); break;
			default: result = val;
			}

			// Write partial result to output vector
			int out_index    = (i*n_qubits + j) / INT_PER_BURST;
			int out_element  = (i*n_qubits + j) % INT_PER_BURST;
			output_vector[out_index].range(32*(out_element+1)-1, 32*out_element) = result;

			/*if(hamiltonian[j + i*n_qubits] == 0){
				temp_vect[j] += ap_xor(input_vector[word_index].range(32*(element_index+1)-1, 32*element_index));
			}
			else if(hamiltonian[j + i*n_qubits] == 1){
				temp_vect[j] += ap_or(input_vector[word_index].range(32*(element_index+1)-1, 32*element_index));
			}
			else if(hamiltonian[j + i*n_qubits] == 2){
				temp_vect[j] += ap_and(input_vector[word_index].range(32*(element_index+1)-1, 32*element_index));
			}
			else if(hamiltonian[j + i*n_qubits] == 3){
				temp_vect[j] += ap_and(input_vector[word_index].range(32*(element_index+1)-1, 32*element_index));
			}
*/






			//std::cout << operations[i][j](0,0) << '\n';
			//temp_vect[j] += operations[i][j](input_vector[word_index].range(32*(element_index+1)-1, 32*element_index));
			//std::cout << hamiltonian[j + i*n_qubits] << '\t' << input_vector[word_index].range(32*(element_index+1)-1, 32*element_index).to_string(16) << '\t' <<  operations[i][j](input_vector[word_index].range(32*(element_index+1)-1, 32*element_index)).to_string(16) << '\t';

		}
		//std::cout << '\n';
	}
	/*for (int i = 0; i < n_qubits; ++i){
		#pragma HLS UNROLL
		int word_index   = i / INT_PER_BURST;
		int element_index = i % INT_PER_BURST;
		output_vector[word_index].range(32*(element_index+1)-1, 32*element_index) = temp_vect[i];
	}*/
}
