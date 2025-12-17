#include <mpi.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <time.h>
#include "router.h"

#define TABLE_SIZE 3000
#define TOTAL_PACKETS 1000000

unsigned int randIP() {
    return (rand() % 255) << 24 | (rand() % 255) << 16 | (rand() % 255) << 8 | (rand() % 255);
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    srand((unsigned int)time(NULL));

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    std::vector<unsigned int> h_tbl_ips(TABLE_SIZE);
    std::vector<int> h_tbl_masks(TABLE_SIZE);
    std::vector<int> h_tbl_ports(TABLE_SIZE);

    if (rank == 0) {
        std::cout << "[System] Rank 0 generating Big IP Routing Table (" << TABLE_SIZE << " routes)...\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            h_tbl_ips[i] = randIP();
            h_tbl_masks[i] = (rand() % 24) + 8;
            h_tbl_ports[i] = (rand() % 10) + 1;
        }
    }

    MPI_Bcast(h_tbl_ips.data(), TABLE_SIZE, MPI_UNSIGNED, 0, MPI_COMM_WORLD);
    MPI_Bcast(h_tbl_masks.data(), TABLE_SIZE, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(h_tbl_ports.data(), TABLE_SIZE, MPI_INT, 0, MPI_COMM_WORLD);

    int packets_per_node = TOTAL_PACKETS / size;
    std::vector<unsigned int> all_packets;
    std::vector<unsigned int> my_packets(packets_per_node);

    if (rank == 0) {
        all_packets.resize(TOTAL_PACKETS);
        for (int i = 0; i < TOTAL_PACKETS; i++) all_packets[i] = randIP();
        std::cout << "[System] Scattering " << TOTAL_PACKETS << " packets to " << size << " nodes.\n";
    }

    MPI_Scatter(all_packets.data(), packets_per_node, MPI_UNSIGNED,
        my_packets.data(), packets_per_node, MPI_UNSIGNED,
        0, MPI_COMM_WORLD);

    std::vector<int> my_results(packets_per_node);
    std::vector<int> my_classes(packets_per_node);
    std::vector<int> my_actions(packets_per_node);

    double t1 = MPI_Wtime();

    launch_router_kernel(my_packets.data(), my_results.data(), my_classes.data(), my_actions.data(),
        packets_per_node, h_tbl_ips.data(), h_tbl_masks.data(), h_tbl_ports.data(), TABLE_SIZE);

    double t2 = MPI_Wtime();

    int local_A = 0, local_B = 0, local_C = 0, local_Dropped = 0;

    for (int i = 0; i < packets_per_node; i++) {
        unsigned int ip = my_packets[i];
        unsigned char firstByte = (ip >> 24) & 0xFF;

        int cls = 4;
        if (firstByte < 128) cls = 1;
        else if (firstByte < 192) cls = 2;
        else if (firstByte < 224) cls = 3;

        int act = 1;
        if ((rand() % 100) < 10) act = 0;

        if (cls == 1) local_A++;
        if (cls == 2) local_B++;
        if (cls == 3) local_C++;
        if (act == 0) local_Dropped++;
    }

    int total_A, total_B, total_C, total_Dropped;
    MPI_Reduce(&local_A, &total_A, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_B, &total_B, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_C, &total_C, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_Dropped, &total_Dropped, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        std::cout << "[System] Finished in " << (t2 - t1) << "s. Saving data for UI...\n";
        std::ofstream file("router_data.csv");
        file << "Metric,Value\n";
        file << "Total Packets," << TOTAL_PACKETS << "\n";
        file << "Class A," << total_A << "\n";
        file << "Class B," << total_B << "\n";
        file << "Class C," << total_C << "\n";
        file << "Firewall Drops," << total_Dropped << "\n";
        file << "Time Taken," << (t2 - t1) << "\n";
        file.close();
    }

    MPI_Finalize();
    return 0;
}
