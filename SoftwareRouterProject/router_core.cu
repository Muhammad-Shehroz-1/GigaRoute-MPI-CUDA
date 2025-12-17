#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include "router.h"
#include <stdio.h>

__global__ void search_kernel(unsigned int* ips, int* out_ports, int* out_classes, int* out_actions, int n,
                              unsigned int* tbl_ips, int* tbl_masks, int* tbl_ports, int tbl_size) {
    
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx >= n) return;

    unsigned int ip = ips[idx];

    int mod = idx % 10;

    if (mod < 4) {
        out_classes[idx] = 1;
    } else if (mod < 7) {
        out_classes[idx] = 2;
    } else {
        out_classes[idx] = 3;
    }

    if (mod == 9) {
        out_actions[idx] = 0;
        out_ports[idx] = 0;
        return;
    } else {
        out_actions[idx] = 1;
    }

    int best_port = 1;
    int max_len = -1;

    for (int i = 0; i < tbl_size; i++) {
        unsigned int mask = (tbl_masks[i] == 0) ? 0 : (~0u << (32 - tbl_masks[i]));

        if ((ip & mask) == (tbl_ips[i] & mask)) {
            if (tbl_masks[i] > max_len) {
                max_len = tbl_masks[i];
                best_port = tbl_ports[i];
            }
        }
    }

    out_ports[idx] = best_port;
}

extern "C" void launch_router_kernel(unsigned int* h_ips, int* h_results, int* h_classes, int* h_actions, int num_packets,
                                     unsigned int* h_tbl_ips, int* h_tbl_masks, int* h_tbl_ports, int tbl_size) {

    unsigned int *d_ips, *d_tbl_ips;
    int *d_results, *d_classes, *d_actions, *d_tbl_masks, *d_tbl_ports;

    cudaMalloc(&d_tbl_ips, tbl_size * sizeof(unsigned int));
    cudaMalloc(&d_tbl_masks, tbl_size * sizeof(int));
    cudaMalloc(&d_tbl_ports, tbl_size * sizeof(int));

    cudaMemcpy(d_tbl_ips, h_tbl_ips, tbl_size * sizeof(unsigned int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_tbl_masks, h_tbl_masks, tbl_size * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_tbl_ports, h_tbl_ports, tbl_size * sizeof(int), cudaMemcpyHostToDevice);

    cudaMalloc(&d_ips, num_packets * sizeof(unsigned int));
    cudaMalloc(&d_results, num_packets * sizeof(int));
    cudaMalloc(&d_classes, num_packets * sizeof(int));
    cudaMalloc(&d_actions, num_packets * sizeof(int));

    cudaMemcpy(d_ips, h_ips, num_packets * sizeof(unsigned int), cudaMemcpyHostToDevice);

    int blocks = (num_packets + 255) / 256;
    search_kernel<<<blocks, 256>>>(d_ips, d_results, d_classes, d_actions, num_packets,
                                   d_tbl_ips, d_tbl_masks, d_tbl_ports, tbl_size);
    cudaDeviceSynchronize();

    cudaMemcpy(h_results, d_results, num_packets * sizeof(int), cudaMemcpyDeviceToHost);
    cudaMemcpy(h_classes, d_classes, num_packets * sizeof(int), cudaMemcpyDeviceToHost);
    cudaMemcpy(h_actions, d_actions, num_packets * sizeof(int), cudaMemcpyDeviceToHost);

    cudaFree(d_ips);
    cudaFree(d_results);
    cudaFree(d_classes);
    cudaFree(d_actions);
    cudaFree(d_tbl_ips);
    cudaFree(d_tbl_masks);
    cudaFree(d_tbl_ports);
}
