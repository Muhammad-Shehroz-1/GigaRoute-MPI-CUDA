#ifndef ROUTER_H
#define ROUTER_H

extern "C" void launch_router_kernel(
    unsigned int* h_ips,
    int* h_results,
    int* h_classes,
    int* h_actions,
    int num_packets,
    unsigned int* h_tbl_ips,
    int* h_tbl_masks,
    int* h_tbl_ports,
    int tbl_size
);

#endif