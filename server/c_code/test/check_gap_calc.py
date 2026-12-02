"""Run a compiled gap_calc library on the fixture CSVs and compare with MATLAB.

    python c_code/test/check_gap_calc.py c_code/gap_calc.so [--tol 1e-9] [--save out.csv]

Calls the library the same way do_nowcast_c_interface.py does (ctypes,
emxArray inputs), using only the standard library. Exits 1 if any value
differs from c_code/test/expected_gap.csv by more than --tol (relative).
"""
import argparse
import csv
import ctypes
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


class DataStruct(ctypes.Structure):
    # Same layout as emxArray_real_T and as do_nowcast_c_interface.DataStruct
    _fields_ = [
        ('data', ctypes.POINTER(ctypes.c_double)),
        ('size', ctypes.POINTER(ctypes.c_int)),
        ('allocatedSize', ctypes.c_int),
        ('numDimensions', ctypes.c_int),
        ('canFreeData', ctypes.c_bool),
    ]


def emx(values):
    data = (ctypes.c_double * len(values))(*values)
    size = (ctypes.c_int * 1)(len(values))
    return ctypes.pointer(DataStruct(data, size, len(values), 1, True))


def empty_emx():
    size = (ctypes.c_int * 1)(0)
    return ctypes.pointer(DataStruct(ctypes.POINTER(ctypes.c_double)(), size, 0, 1, True))


def read_columns(name):
    """All columns after the date column, empty cells as NaN."""
    with open(os.path.join(HERE, 'data', name), newline='') as f:
        rows = [r for r in csv.reader(f) if r]
    return [[float(r[c]) if r[c].strip() else math.nan for r in rows] for c in range(1, len(rows[0]))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('library')
    ap.add_argument('--tol', type=float, default=1e-9, help='max relative difference allowed')
    ap.add_argument('--save', help='write the library output to this CSV')
    args = ap.parse_args()

    # gap_calc(GDPC1, FEDFUNDS..SP500, BAA, AAA, DGS10, DGS1)
    columns = (read_columns('quarterly_data.csv') + read_columns('monthly_data.csv')
               + read_columns('monthly_spread_data.csv'))
    assert len(columns) == 12, len(columns)

    lib = ctypes.CDLL(os.path.abspath(args.library))
    gap_calc = lib.gap_calc
    gap_calc.argtypes = [ctypes.POINTER(DataStruct)] * 13
    gap_calc.restype = None
    inputs = [emx(c) for c in columns]
    result = empty_emx()
    gap_calc(*inputs, result)
    got = [result.contents.data[i] for i in range(result.contents.size[0])]

    if args.save:
        with open(args.save, 'w') as f:
            f.writelines(f'{v!r}\n' for v in got)

    with open(os.path.join(HERE, 'expected_gap.csv')) as f:
        expected = [float(line) for line in f if line.strip()]

    if len(got) != len(expected):
        print(f'FAIL: {len(got)} values, expected {len(expected)}')
        return 1
    identical = sum(g == e or (math.isnan(g) and math.isnan(e)) for g, e in zip(got, expected))
    nan_mismatch = sum(math.isnan(g) != math.isnan(e) for g, e in zip(got, expected))
    rel = [abs(g - e) / max(abs(e), 1e-12) for g, e in zip(got, expected)
           if not (math.isnan(g) or math.isnan(e))]
    worst = max(rel, default=0.0)
    print(f'{len(got)} values, {identical} bit-identical, max rel diff {worst:.3g}, NaN mismatches {nan_mismatch}')
    if nan_mismatch or worst > args.tol:
        print(f'FAIL: differs from MATLAB by more than {args.tol:g}')
        return 1
    print('PASS: same as MATLAB')
    return 0


if __name__ == '__main__':
    sys.exit(main())
