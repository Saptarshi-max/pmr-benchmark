#!/usr/bin/env python3
"""
Generate markdown report from benchmark CSV results
"""

import pandas as pd
import sys
from pathlib import Path
from datetime import datetime

def load_benchmark_data(results_dir):
    """Load all benchmark CSV files"""
    raw_dir = results_dir / 'raw'
    
    all_data = []
    csv_files = list(raw_dir.glob('*.csv'))
    
    if not csv_files:
        print("Warning: No CSV files found in", raw_dir)
        return pd.DataFrame()
    
    for csv_file in csv_files:
        try:
            # Try UTF-16 first (PowerShell redirection), then UTF-8
            try:
                df = pd.read_csv(csv_file, encoding='utf-16', on_bad_lines='skip', engine='python')
            except:
                df = pd.read_csv(csv_file, encoding='utf-8', on_bad_lines='skip', engine='python')
            all_data.append(df)
        except Exception as e:
            print(f"Error reading {csv_file}: {e}")
    
    if all_data:
        df = pd.concat(all_data, ignore_index=True)
        if 'benchmark' in df.columns:
            df = df.dropna(subset=['benchmark', 'allocator'])
            df = df[df['benchmark'].astype(str).str.lower() != 'nan']
        return df
    return pd.DataFrame()

def format_time(microseconds):
    """Format time in microseconds to readable string"""
    if microseconds < 1000:
        return f"{microseconds:.2f} µs"
    elif microseconds < 1000000:
        return f"{microseconds/1000:.2f} ms"
    else:
        return f"{microseconds/1000000:.2f} s"

def calculate_speedup(baseline, test):
    """Calculate speedup ratio"""
    if test == 0:
        return float('inf')
    return baseline / test

def generate_report(df, output_file):
    """Generate markdown report"""
    if df.empty:
        raise ValueError("No benchmark data available")

    df = df.copy()
    df = df.dropna(subset=['benchmark', 'allocator'])
    df['benchmark'] = df['benchmark'].astype(str)
    df['allocator'] = df['allocator'].astype(str)
    df = df[df['benchmark'].str.lower() != 'nan']
    
    with open(output_file, 'w') as f:
        # Header
        f.write("# PMR vs STD Containers - Benchmark Report\n\n")
        f.write(f"**Generated:** {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\n\n")
        f.write("---\n\n")
        
        # Summary statistics
        f.write("## Executive Summary\n\n")
        
        # Get unique benchmarks
        benchmarks = df['benchmark'].unique()
        
        summary_data = []
        for bench in benchmarks:
            bench_df = df[df['benchmark'] == bench]
            
            std_row = bench_df[bench_df['allocator'].str.contains('std', case=False)]
            pmr_row = bench_df[bench_df['allocator'].str.contains('pmr', case=False)]
            
            if not std_row.empty and not pmr_row.empty:
                std_mean = std_row.iloc[0]['mean']
                pmr_mean = pmr_row.iloc[0]['mean']
                speedup = calculate_speedup(std_mean, pmr_mean)
                
                std_cv = std_row.iloc[0]['cv_percent']
                pmr_cv = pmr_row.iloc[0]['cv_percent']
                determinism_improvement = calculate_speedup(std_cv, pmr_cv) if pmr_cv > 0 else 0
                
                summary_data.append({
                    'Benchmark': bench.replace('_', ' ').title(),
                    'Speedup': f"{speedup:.2f}x",
                    'Determinism': f"{determinism_improvement:.2f}x better"
                })
        
        if summary_data:
            f.write("| Benchmark | PMR Speedup | Determinism Improvement |\n")
            f.write("|-----------|-------------|-------------------------|\n")
            for row in summary_data:
                f.write(f"| {row['Benchmark']} | {row['Speedup']} | {row['Determinism']} |\n")
            f.write("\n")
        
        # Detailed results for each benchmark
        f.write("## Detailed Results\n\n")
        
        for bench in benchmarks:
            bench_df = df[df['benchmark'] == bench]
            
            f.write(f"### {bench.replace('_', ' ').title()}\n\n")
            
            # Create comparison table
            f.write("| Allocator | Mean | Min | Max | Median | StdDev | P95 | P99 | CV% |\n")
            f.write("|-----------|------|-----|-----|--------|--------|-----|-----|-----|\n")
            
            for _, row in bench_df.iterrows():
                f.write(f"| {row['allocator']} | "
                       f"{row['mean']:.2f} µs | "
                       f"{row['min']:.2f} µs | "
                       f"{row['max']:.2f} µs | "
                       f"{row['median']:.2f} µs | "
                       f"{row['stddev']:.2f} µs | "
                       f"{row['p95']:.2f} µs | "
                       f"{row['p99']:.2f} µs | "
                       f"{row['cv_percent']:.2f}% |\n")
            
            f.write("\n")
            
            # Analysis
            std_rows = bench_df[bench_df['allocator'].str.contains('std', case=False)]
            pmr_rows = bench_df[bench_df['allocator'].str.contains('pmr|monotonic|pool', case=False)]
            
            if not std_rows.empty and not pmr_rows.empty:
                std_mean = std_rows.iloc[0]['mean']
                std_cv = std_rows.iloc[0]['cv_percent']
                
                best_pmr = pmr_rows.loc[pmr_rows['mean'].idxmin()]
                pmr_mean = best_pmr['mean']
                pmr_cv = best_pmr['cv_percent']
                pmr_name = best_pmr['allocator']
                
                speedup = calculate_speedup(std_mean, pmr_mean)
                det_improvement = calculate_speedup(std_cv, pmr_cv) if pmr_cv > 0 else 0
                
                f.write(f"**Analysis:** {pmr_name} is {speedup:.2f}x faster than std with "
                       f"{det_improvement:.2f}x better determinism (lower CV).\n\n")
            
            f.write("---\n\n")
        
        # Recommendations
        f.write("## Recommendations\n\n")
        f.write("### When to Use PMR Containers\n\n")
        f.write("1. **Embedded Systems**: Limited memory, need predictable allocation patterns\n")
        f.write("2. **Real-time Applications**: Require deterministic performance (low CV)\n")
        f.write("3. **High-Performance Computing**: Want to minimize allocation overhead\n")
        f.write("4. **Scope-based Allocation**: Objects have well-defined lifetimes\n\n")
        
        f.write("### When to Use Standard Containers\n\n")
        f.write("1. **General Purpose**: Don't have strict performance requirements\n")
        f.write("2. **Long-lived Objects**: Need dynamic growth over long periods\n")
        f.write("3. **Shared Ownership**: Objects passed between different scopes\n")
        f.write("4. **Simplicity**: Want familiar STL interfaces without additional setup\n\n")
        
        f.write("---\n\n")
        f.write("## Methodology\n\n")
        f.write("- Each benchmark was run multiple iterations\n")
        f.write("- Statistics calculated: mean, min, max, median, stddev, P95, P99, CV\n")
        f.write("- PMR containers used `monotonic_buffer_resource` and `unsynchronized_pool_resource`\n")
        f.write("- All benchmarks compiled with `-O3` optimization\n")
        f.write("- Results may vary based on hardware and compiler version\n\n")

def main():
    if len(sys.argv) < 2:
        print("Usage: python3 generate_report.py <results_directory>")
        sys.exit(1)
    
    results_dir = Path(sys.argv[1])
    
    if not results_dir.exists():
        print(f"Error: Directory {results_dir} does not exist")
        sys.exit(1)
    
    # Load data
    print(f"Loading benchmark data from {results_dir}/raw...")
    df = load_benchmark_data(results_dir)
    
    if df.empty:
        print("Error: No data loaded")
        sys.exit(1)
    
    print(f"Loaded {len(df)} benchmark results")
    
    # Generate report
    reports_dir = results_dir / 'reports'
    reports_dir.mkdir(exist_ok=True)
    
    output_file = reports_dir / 'benchmark_report.md'
    print(f"Generating report: {output_file}")
    
    generate_report(df, output_file)
    
    print("Report generated successfully!")
    print(f"\nView the report:")
    print(f"  cat {output_file}")

if __name__ == '__main__':
    main()
