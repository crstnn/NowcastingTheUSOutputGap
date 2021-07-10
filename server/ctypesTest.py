from ctypes.util import find_library
import ctypes

# a = ctypes.cdll.LoadLibrary("C:/WINDOWS/system32/kernel32.dll")
# c = ctypes.cdll.LoadLibrary("C:/WINDOWS/system32/MSVCRT.dll")
# b = ctypes.cdll.LoadLibrary("C:/Users/crstn/Ccompiler/bin/libgcc_s_seh-1.dll")
# d = ctypes.cdll.LoadLibrary("C:/Users/crstn/Ccompiler/bin/libstdc++-6.dll")

p = './codegen/dll/gap_calc/gap_calc.dll'
p2 = "C:\\Users\\crstn\\Desktop\\outputGapProject\\MATLAB_code_v2\\codegen\\dll\\gap_calc\\gap_calc.dll"
p3 = "C:\\Users\\crstn\\Desktop\\outputGapProject\\nowcastingTheUSOutputGap\\codegen\\dll\\gap_calc\\gap_calc.dll"

nowcastAlg = ctypes.cdll.LoadLibrary(p)

#os.add_dll_directory(str(os.getcwd()) + '\codegen')

nowcastAlg.gap_calc.argtypes = [ctypes.POINTER(ctypes.POINTER(ctypes.c_double))] * 12
nowcastAlg.gap_calc.restype = [ctypes.POINTER(ctypes.POINTER(ctypes.c_double))] * 2

nowcastAlg.RUN_ME(*[monthlyArgs, monthlySpreadArgs, quarterlyArgs])