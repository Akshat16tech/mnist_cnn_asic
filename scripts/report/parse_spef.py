import re
from collections import defaultdict

def analyze_crosstalk(spef_file):
    coupling = defaultdict(float)
    in_cap_section = False
    
    print(f"Analyzing {spef_file}...")
    
    with open(spef_file) as f:
        for line in f:
            line = line.strip()
            if line.startswith("*CAP"):
                in_cap_section = True
                continue
            if line.startswith("*RES") or line.startswith("*END"):
                in_cap_section = False
                continue
            
            if in_cap_section:
                parts = line.split()
                # Coupling cap has 4 parts: index, net1, net2, value
                if len(parts) == 4:
                    _, n1, n2, cap = parts
                    try:
                        # Clean up net names (remove pin suffixes like :1)
                        n1_clean = n1.split(':')[0]
                        n2_clean = n2.split(':')[0]
                        coupling[(n1_clean, n2_clean)] += float(cap)
                    except ValueError:
                        continue

    # Sort and print top 10 aggressor/victim pairs
    print("\nTen net pairs with the most coupling capacitance, fF")
    top10 = sorted(coupling.items(), key=lambda x: -x[1])[:10]
    for (n1, n2), cap in top10:
        print(f"{n1:30s} <--> {n2:30s} : {cap:.4f} fF")

if __name__ == "__main__":
    # Path to the nominal corner SPEF file
    spef_path = "../pnr/openlane/runs/so_ef854d9_eco2/final/spef/nom/mnist_cnn_top.nom.spef"
    try:
        analyze_crosstalk(spef_path)
    except FileNotFoundError:
        print(f"Error: Could not find {spef_path}. Did the run finish?")

