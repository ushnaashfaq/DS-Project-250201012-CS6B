<div align="center">



\# 📦 Parcel Record Retrieval Benchmark



\*\*Array vs Singly Linked List vs Binary Search Tree\*\*



Ushna Ashfaq · 250201012 · CS6B · Data Structures, Fall 2026



</div>



\---



\## 🎯 Problem

Courier records must be searched, added, updated and deleted quickly by \*\*Tracking ID\*\*.

This project measures how three data structures handle \*\*10k to 100k records\*\*.



\## 🧱 Data Structures

| Structure | Role | Search (average) |

|---|---|---|

| Dynamic Array | Baseline | O(n) |

| Singly Linked List | Intermediate | O(n) |

| Binary Search Tree | Optimized | O(log n) |



\## 📊 Results (N = 100,000)

| Structure | Insert (ms) | Search (ms) | Update (ms) | Delete (ms) | Peak RAM (MB) |

|---|--:|--:|--:|--:|--:|

| Array | 11766 | 1183 | 1201 | 32657 | 31.79 |

| Linked List | 47245 | 4803 | 4830 | 4831 | \*\*17.40\*\* |

| \*\*BST\*\* 🏆 | \*\*185\*\* | \*\*7\*\* | \*\*9\*\* | \*\*9\*\* | 18.98 |



> Search, update and delete times are for 10,000 operations.



\## ✅ Verdict

\- 🥇 \*\*Best:\*\* BST, fastest in every operation

\- ⚠️ \*\*Worst for operations on loaded data:\*\* Array, due to costly deletes

\- 🐢 \*\*Slowest to load and search:\*\* Linked List



\## ▶️ How to Run

Run in PowerShell from the project folder:

```powershell

mkdir data -Force

g++ data\_scripts/generate.cpp -o generate

.\\generate.exe

g++ -std=c++17 -O2 src/main.cpp -o main

.\\main.exe

```

Benchmarks:

```powershell

g++ -std=c++17 -O2 benchmarks/benchmark.cpp -o benchmark

.\\benchmark.exe

g++ -std=c++17 -O2 benchmarks/memory.cpp -o memory

foreach ($n in 10000,25000,50000,100000) { foreach ($s in 1,2,3) { "$s $n" | .\\memory.exe } }

```



\## 📁 Project Structure

| Folder | Contents |

|---|---|

| `src/` | Data structures and menu program |

| `data\_scripts/` | Dataset generator and sample input |

| `benchmarks/` | Benchmark code and CSV results |

| `report/` | Technical report |

