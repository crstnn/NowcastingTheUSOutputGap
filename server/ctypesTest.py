from ctypes.util import find_library
import ctypes

theDll = find_library('.dll')
print(theDll)

nowcastAlg = ctypes.CDLL('./codegen/dll/RUN_ME/RUN_ME.dll')
