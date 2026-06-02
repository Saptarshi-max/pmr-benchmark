#!/usr/bin/env python3
"""
Generate visualization plots from benchmark results
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from pathlib import Path
import sys

def create_comparison_plot(df, benchmark_name, output_dir):
    """Create comparison bar chart for a specific benchmark"""
    filtered = df[df['benchmark'] == benchmark_name]
    
    if filtered.empty:
        return
    
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))
    
    # Plot 1: Mean time comparison
    allocators = filtered['allocator'].tolist()
    means = filtered['mean'].tolist()
    stds = filtered['stddev'].tolist()
    
    colors = plt.get_cmap('tab10').colors
    x_pos = np.arange(len(allocators))
    
    bars = ax1.bar(x_pos, means, yerr=stds, capsize=5, 
                   color=[colors[i % len(colors)] for i in range(len(allocators))], alpha=0.8)
    ax1.set_xlabel('Allocator Type', fontsize=12)
    ax1.set_ylabel('Mean Time (µs)', fontsize=12)
    ax1.set_title(f'{benchmark_name.replace("_", " ").title()} - Performance', 
                  fontsize=14, fontweight='bold')
    ax1.set_xticks(x_pos)
    ax1.set_xticklabels(allocators, rotation=15, ha='right')
    ax1.grid(axis='y', alpha=0.3)
    
    # Add value labels on bars
    for bar in bars:
        height = bar.get_height()
        ax1.text(bar.get_x() + bar.get_width()/2., height,
                f'{height:.1f}',
                ha='center', va='bottom', fontsize=10)
    
    # Plot 2: Coefficient of variation (determinism)
    cvs = filtered['cv_percent'].tolist()
    
    bars2 = ax2.bar(x_pos, cvs, color=[colors[i % len(colors)] for i in range(len(allocators))], alpha=0.8)
    ax2.set_xlabel('Allocator Type', fontsize=12)
    ax2.set_ylabel('Coefficient of Variation (%)', fontsize=12)
    ax2.set_title(f'{benchmark_name.replace("_", " ").title()} - Determinism', 
                  fontsize=14, fontweight='bold')
    ax2.set_xticks(x_pos)
    ax2.set_xticklabels(allocators, rotation=15, ha='right')
    ax2.grid(axis='y', alpha=0.3)
    
    # Add value labels
    for bar in bars2:
        height = bar.get_height()
        ax2.text(bar.get_x() + bar.get_width()/2., height,
                f'{height:.1f}%',
                ha='center', va='bottom', fontsize=10)
    
    # Add note about lower is better
    ax2.text(0.5, 0.95, 'Lower is better (more deterministic)', 
            transform=ax2.transAxes, ha='center', va='top',
            fontsize=9, style='italic', color='gray')
    
    plt.tight_layout()
    
    # Save
    output_file = output_dir / f'{benchmark_name}_comparison.png'
    plt.savefig(output_file, dpi=150, bbox_inches='tight')
    print(f"Generated: {output_file}")
    plt.close()

def create_percentile_plot(df, benchmark_name, output_dir):
    """Create percentile comparison plot"""
    filtered = df[df['benchmark'] == benchmark_name]
    
    if filtered.empty:
        return
    
    fig, ax = plt.subplots(figsize=(10, 6))
    
    allocators = filtered['allocator'].tolist()
    
    # Percentiles: min, median, p95, p99, max
    metrics = ['min', 'median', 'p95', 'p99', 'max']
    x = np.arange(len(metrics))
    width = 0.25
    
    colors = plt.get_cmap('tab10').colors
    width = min(0.25, 0.8 / max(len(allocators), 1))
    
    for i, allocator in enumerate(allocators):
        row = filtered[filtered['allocator'] == allocator].iloc[0]
        values = [row['min'], row['median'], row['p95'], row['p99'], row['max']]
        
        offset = width * (i - len(allocators) / 2 + 0.5)
        ax.bar(x + offset, values, width, label=allocator, 
               color=colors[i % len(colors)], alpha=0.8)
    
    ax.set_xlabel('Percentile', fontsize=12)
    ax.set_ylabel('Time (µs)', fontsize=12)
    ax.set_title(f'{benchmark_name.replace("_", " ").title()} - Percentile Distribution', 
                 fontsize=14, fontweight='bold')
    ax.set_xticks(x)
    ax.set_xticklabels(metrics)
    ax.legend()
    ax.grid(axis='y', alpha=0.3)
    
    plt.tight_layout()
    
    output_file = output_dir / f'{benchmark_name}_percentiles.png'
    plt.savefig(output_file, dpi=150, bbox_inches='tight')
    print(f"Generated: {output_file}")
    plt.close()

def create_speedup_summary(df, output_dir):
    """Create summary speedup chart across all benchmarks"""
    benchmarks = df['benchmark'].unique()
    
    speedups = []
    determinism_improvements = []
    benchmark_names = []
    
    for bench in benchmarks:
        filtered = df[df['benchmark'] == bench]
        std_rows = filtered[filtered['allocator'].str.contains('std', case=False, na=False)]
        pmr_rows = filtered[filtered['allocator'].str.contains('pmr', case=False, na=False)]

        if std_rows.empty or pmr_rows.empty:
            continue

        std_row = std_rows.iloc[0]
        pmr_row = pmr_rows.loc[pmr_rows['mean'].idxmin()]
        
        speedup = std_row['mean'] / pmr_row['mean']
        det_improvement = std_row['cv_percent'] / pmr_row['cv_percent']
        
        speedups.append(speedup)
        determinism_improvements.append(det_improvement)
        benchmark_names.append(bench.replace('_', '\n'))
    
    if not speedups:
        return
    
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))
    
    # Speedup chart
    x_pos = np.arange(len(benchmark_names))
    bars1 = ax1.barh(x_pos, speedups, color='#51cf66', alpha=0.8)
    ax1.set_yticks(x_pos)
    ax1.set_yticklabels(benchmark_names)
    ax1.set_xlabel('Speedup (x)', fontsize=12)
    ax1.set_title('PMR Performance Improvement\n(pmr::monotonic vs std)', 
                  fontsize=14, fontweight='bold')
    ax1.axvline(x=1, color='red', linestyle='--', linewidth=1, alpha=0.5)
    ax1.grid(axis='x', alpha=0.3)
    
    # Add value labels
    for i, bar in enumerate(bars1):
        width = bar.get_width()
        ax1.text(width, bar.get_y() + bar.get_height()/2.,
                f'{width:.2f}x',
                ha='left', va='center', fontsize=10)
    
    # Determinism chart
    bars2 = ax2.barh(x_pos, determinism_improvements, color='#74c0fc', alpha=0.8)
    ax2.set_yticks(x_pos)
    ax2.set_yticklabels(benchmark_names)
    ax2.set_xlabel('Determinism Improvement (x)', fontsize=12)
    ax2.set_title('PMR Determinism Improvement\n(variance reduction)', 
                  fontsize=14, fontweight='bold')
    ax2.axvline(x=1, color='red', linestyle='--', linewidth=1, alpha=0.5)
    ax2.grid(axis='x', alpha=0.3)
    
    # Add value labels
    for i, bar in enumerate(bars2):
        width = bar.get_width()
        ax2.text(width, bar.get_y() + bar.get_height()/2.,
                f'{width:.1f}x',
                ha='left', va='center', fontsize=10)
    
    plt.tight_layout()
    
    output_file = output_dir / 'speedup_summary.png'
    plt.savefig(output_file, dpi=150, bbox_inches='tight')
    print(f"Generated: {output_file}")
    plt.close()

def main():
    if len(sys.argv) > 1:
        results_dir = Path(sys.argv[1])
    else:
        results_dir = Path('results')
    
    raw_dir = results_dir / 'raw'
    plots_dir = results_dir / 'plots'
    
    if not raw_dir.exists():
        print(f"Error: {raw_dir} not found", file=sys.stderr)
        sys.exit(1)
    
    plots_dir.mkdir(parents=True, exist_ok=True)
    
    print("Generating plots...")
    
    # Load all CSV files
    all_dfs = []
    for csv_file in raw_dir.glob('*.csv'):
        try:
            # Try UTF-16 first (PowerShell redirection), then UTF-8
            try:
                df = pd.read_csv(csv_file, encoding='utf-16')
            except:
                df = pd.read_csv(csv_file, encoding='utf-8')
            all_dfs.append(df)
        except Exception as e:
            print(f"Error loading {csv_file}: {e}", file=sys.stderr)
    
    if not all_dfs:
        print("No CSV files found", file=sys.stderr)
        sys.exit(1)
    
    combined_df = pd.concat(all_dfs, ignore_index=True)
    combined_df = combined_df.dropna(subset=['benchmark', 'allocator'])
    combined_df['benchmark'] = combined_df['benchmark'].astype(str)
    combined_df['allocator'] = combined_df['allocator'].astype(str)
    combined_df = combined_df[combined_df['benchmark'].str.lower() != 'nan']
    
    # Generate plots for each benchmark
    benchmarks = combined_df['benchmark'].unique()
    
    for bench in benchmarks:
        create_comparison_plot(combined_df, bench, plots_dir)
        create_percentile_plot(combined_df, bench, plots_dir)
    
    # Generate summary
    create_speedup_summary(combined_df, plots_dir)
    
    print(f"\nAll plots saved to: {plots_dir}")
    print("Done!")

if __name__ == '__main__':
    main()