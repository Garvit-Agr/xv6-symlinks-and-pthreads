import subprocess
import time
import random
import matplotlib.pyplot as plt

EXECUTABLE = "./birthday-boy"
USERNAME = "garvit.agrawal" 

def generate_graph(V, E, T, src=0):
    """Generates a connected graph string matching the V E N T input format."""
    edges = []
    
    # 1. Generate a spanning tree to guarantee the graph is fully connected
    for i in range(1, V):
        u = random.randint(0, i - 1)
        edges.append(f"{u} {i}")
    
    # 2. Add the remaining random edges
    remaining_edges = E - (V - 1)
    for _ in range(remaining_edges):
        u = random.randint(0, V - 1)
        v = random.randint(0, V - 1)
        edges.append(f"{u} {v}")
    
    # 3. Format header and return full string
    header = f"{V} {E} {src} {T}\n"
    return header + "\n".join(edges) + "\n"

def run_benchmark(graph_str):
    """Feeds the graph to the C program via stdin and returns the runtime."""
    start = time.perf_counter()
    # check=True forces a CalledProcessError if the C executable fails
    subprocess.run([EXECUTABLE], input=graph_str, text=True, capture_output=True, check=True)
    return time.perf_counter() - start

def apply_watermark():
    """Applies the exact watermark formatting required by the assignment."""
    plt.text(
        0.95, 0.95,
        USERNAME,
        ha="right", va="top",
        transform=plt.gca().transAxes,
        fontsize=10, color="gray", alpha=0.7,
    )

def plot_runtime_vs_V():
    """Generates Plot 1: Runtime vs V for a fixed number of threads."""
    T = 4 
    V_vals = [500, 1000, 2000, 4000, 8000]
    E_vals = [v * 10 for v in V_vals] 
    avg_runtimes = []
    
    print(f"--- Running Plot 1 Benchmarks (Fixed T={T}) ---")
    for V, E in zip(V_vals, E_vals):
        times = []
        for _ in range(5): # Averaged over 5 different edge sets
            g_str = generate_graph(V, E, T)
            times.append(run_benchmark(g_str))
        avg = sum(times) / len(times)
        avg_runtimes.append(avg)
        print(f"V={V:4d}, E={E:5d} -> Avg Time: {avg:.4f}s")
    
    # Calculate expected O(VE) complexity curve using least squares fit for 'k'
    # Minimizing the squared error between empirical time (t) and expected time (k * V * E)
    x_vals = [V * E for V, E in zip(V_vals, E_vals)]
    sum_xt = sum(x * t for x, t in zip(x_vals, avg_runtimes))
    sum_xx = sum(x**2 for x in x_vals)
    k = sum_xt / sum_xx
    
    theoretical_times = [k * x for x in x_vals]
    
    plt.figure(figsize=(10, 6))
    plt.plot(V_vals, avg_runtimes, marker='o', linestyle='-', label="Empirical Runtime")
    plt.plot(V_vals, theoretical_times, linestyle='--', color='red', label=f"Expected $O(VE)$ (k={k:.2e})")
    
    plt.xlabel("Number of Vertices (V)")
    plt.ylabel("Runtime (seconds)")
    plt.title(f"Bellman-Ford Runtime vs. Vertices (Fixed Threads={T})")
    plt.legend()
    
    apply_watermark()
    plt.savefig("runtime_vs_v.png", dpi=300)
    plt.close()

def plot_runtime_vs_T():
    """Generates Plot 2: Runtime vs Threads for a fixed V and E."""
    V = 4000
    E = 40000
    T_vals = [1, 2, 3, 4, 5, 6, 8, 10] 
    avg_runtimes = []
    
    print(f"\n--- Running Plot 2 Benchmarks (Fixed V={V}, E={E}) ---")
    for T in T_vals:
        times = []
        for _ in range(5): # Averaged over 5 different edge sets
            g_str = generate_graph(V, E, T)
            times.append(run_benchmark(g_str))
        avg = sum(times) / len(times)
        avg_runtimes.append(avg)
        print(f"T={T:2d} -> Avg Time: {avg:.4f}s")
    
    plt.figure(figsize=(10, 6))
    plt.plot(T_vals, avg_runtimes, marker='s', linestyle='-', color='green', label=f"Fixed Size (V={V}, E={E})")
    
    plt.xlabel("Number of Threads (T)")
    plt.ylabel("Runtime (seconds)")
    plt.title("Bellman-Ford Runtime vs. Number of Threads")
    plt.xticks(T_vals)
    plt.legend()
    
    apply_watermark()
    plt.savefig("runtime_vs_t.png", dpi=300)
    plt.close()

if __name__ == "__main__":
    print("Performing warm-up run...")
    warmup_str = generate_graph(100, 1000, 2)
    run_benchmark(warmup_str)
    
    plot_runtime_vs_V()
    plot_runtime_vs_T()
    print("\nBenchmarking Complete. Saved 'runtime_vs_v.png' and 'runtime_vs_t.png'.")