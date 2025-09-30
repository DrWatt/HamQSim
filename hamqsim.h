#ifndef HAMQSIM_H_
#define HAMQSIM_H_

#include "ap_int.h"
//#include "hls_stream.h"
#define N_INPUT 8
#define BUS_WIDTH 64
#define INT_PER_BURST (BUS_WIDTH / 32)


// Had to add a max size of the system
#define MAX_SIZE 1024
// Prototype of top level function for C-synthesis
void Ham_simulator(
		ap_uint<32> n_qubits,
	    ap_uint<BUS_WIDTH>* input_vector,
		ap_uint<BUS_WIDTH>* output_vector,
		ap_uint<32> n_hterms,
		ap_uint<2>* hamiltonian
);


#endif
