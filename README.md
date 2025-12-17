⚡ GigaRoute: High-Performance Distributed Software Router

A Hybrid MPI + CUDA Packet Processing Engine

📌 Project Overview

In modern networking, core routers are often overwhelmed by 10+ GB/s traffic, leading to bottlenecks and packet loss. Traditional hardware-based solutions such as TCAM are effective but expensive, rigid, and difficult to modify.

GigaRoute is a software-defined, high-performance router designed as a cost-effective and scalable alternative.
It uses a Master–Worker distributed architecture to scale horizontally across multiple nodes and vertically by offloading compute-intensive tasks—IP classification and routing—to the GPU using CUDA.

🚀 Key Features

Distributed Scaling
Uses OpenMPI to split massive traffic loads (1,000,000+ packets) across multiple computing nodes.

Massive Parallelism
CUDA kernels assign one GPU thread per packet, enabling thousands of routing lookups to be processed simultaneously.

Three-Stage Packet Pipeline
In a single GPU pass:

IP Classification (Class A / B / C)

Firewall Filtering

Longest Prefix Match (LPM) Routing

Memory Optimization
The routing table is optimized for GPU access, enabling fast read-only lookups for high-throughput routing.

Real-Time Monitoring Dashboard
A Streamlit + Plotly dashboard visualizes throughput, latency, firewall drops, and traffic classification in real time.

📊 Performance & Results

Testing with 1,000,000 packets demonstrated a significant performance improvement over traditional CPU-based routing:

Speedup
~25 ms GPU execution time
≈ 18× faster than the ~450 ms estimated serial CPU execution

Throughput
150.31 Mpps (Million Packets Per Second)

Security
Integrated firewall successfully identifies and drops ~10% of malicious or restricted traffic in real time.

⚙️ How to Build & Run
🔧 Prerequisites

Visual Studio 2022 (Desktop Development with C++)

NVIDIA CUDA Toolkit 12.x

Microsoft MPI SDK

Python 3.x

streamlit

plotly

pandas

🧱 Step 1: Compile the Backend

Open SoftwareRouterProject.sln in Visual Studio 2022

Set configuration to Release | x64

Build the solution to generate the executable

🖥️ Step 2: Launch the Dashboard & Router
Start the UI Dashboard
python -m streamlit run dashboard.py

Run the MPI Cluster
mpiexec -n 4 SoftwareRouterProject.exe


This launches 1 Master node and 3 Worker nodes by default.

🧰 Tech Stack

C++

CUDA

OpenMPI

Python

Streamlit

Plotly

👨‍💻 Developer

Muhammad Shahrooz


📜 License

This project is for academic and educational purposes.
Feel free to fork, study, and extend.
