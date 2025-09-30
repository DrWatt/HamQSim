#include <iostream>

#include "hamqsim.h"
//#include "hamqsim.cpp"



int main(){
	ap_uint<32> len = 8;
	ap_uint<32> h_len = 3;
	int word_count = (len + INT_PER_BURST - 1) / INT_PER_BURST;


	ap_uint<BUS_WIDTH> *in  = (ap_uint<BUS_WIDTH> *)malloc(word_count * sizeof(ap_uint<BUS_WIDTH>));
	ap_uint<BUS_WIDTH> *out = (ap_uint<BUS_WIDTH> *)malloc(word_count * sizeof(ap_uint<BUS_WIDTH>)*h_len);

	ap_uint<32> final_results[8];
	ap_uint<2> *hamiltonian = (ap_uint<2> *)malloc(h_len * len * sizeof(ap_uint<2>));


	ap_uint<32> input_v[8] = {
			0xF0F0F0F0,0xFEF3F1F2,0x128A4EF0,0xF0F0F0F0,0xF0F0F0F0,0xF0F0F0F0,0xF0F0F0F0,0xF0F0F0F0

	};
	//ap_uint<32> output_v[N_INPUT];

	// Initialize input (pack 32-bit ints into ap_uint<512>)
	    for (int i = 0; i < len; i++) {
	        int word_index   = i / INT_PER_BURST;
	        int element_index = i % INT_PER_BURST;
	        in[word_index].range(32*(element_index+1)-1, 32*element_index) = input_v[i];
			//std::cout << "input\n" << in[word_index].range(32*(element_index+1)-1, 32*element_index) << '\t' << word_index << '\t' << element_index << '\t' << i << '\n';
	 }

	    for (int i = 0; i < h_len*len; i++) {
	        hamiltonian[i] = i % 4;
	 }



	Ham_simulator(len,in, out,h_len, hamiltonian);


	for (int i = 0; i < h_len; ++i) {
	        for (int j = 0; j < len; ++j) {
	        	int idx = i * len  + j;
	        	int word_index   = idx / INT_PER_BURST;
	        	int element_index = idx % INT_PER_BURST;
	            final_results[j] += out[word_index].range(32*(element_index+1)-1, 32*element_index);
	            std::cout << "output\n" <<  out[word_index].range(32*(element_index+1)-1, 32*element_index) << '\t' << word_index << '\t' << element_index << '\t' << i << '\n';
	        }
	    }
	for (int i = 0; i < len; ++i){
		std::cout << "\nfinal output\n" << final_results[i] << '\n';
	}
	/*for (int i = 0; i < len; i++) {
	        int word_index   = i / INT_PER_BURST;
	        int element_index = i % INT_PER_BURST;
	        int value = out[word_index].range(32*(element_index+1)-1, 32*element_index);
			std::cout << "output\n" << out[word_index].range(32*(element_index+1)-1, 32*element_index) << '\t' << word_index << '\t' << element_index << '\t' << i << '\n';

	        //if (value != i + 1) {
	        //    printf("Error at %d! got %d expected %d\n", i, value, i+1);
	        //    return 1;
	        //}
	    }*/
	//for (int i = 0; i < N_INPUT; ++i){
	//	std::cout << i << " input => " << output_v[i] << '\n';
	//}
	return 0;
}
