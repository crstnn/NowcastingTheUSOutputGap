import ctypes

class DataStruct(ctypes.Structure):
    _fields_ = [
        ('data', ctypes.POINTER(ctypes.c_double)),
        ('size', ctypes.POINTER(ctypes.c_int)),
        ('allocatedSize', ctypes.c_int),
        ('numDimensions', ctypes.c_int),
        ('canFreeData', ctypes.c_bool)
    ]

def create_EMX_array2(arr):
    rows = 1
    cols = len(arr)
    numEl = rows * cols

    array = (ctypes.c_double * len(arr))(*arr)

    size_list = [rows, cols]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = numEl
    numDimensions = 2
    canFreeData = True
    return ctypes.pointer(DataStruct(array, size, allocatedSize, numDimensions, canFreeData))


def create_EMX_array3():

    array = ctypes.POINTER(ctypes.c_double)()

    size_list = [0]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = 0
    numDimensions = 1
    canFreeData = True
    return ctypes.pointer(DataStruct(array, size, allocatedSize, numDimensions, canFreeData))

def create_EMX_array(arr):
    rows = len(arr)
    cols = 1
    numEl = rows * cols

    array = (ctypes.c_double * len(arr))(*arr)

    size_list = [rows, cols]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = numEl
    numDimensions = 2
    canFreeData = False
    return ctypes.pointer(DataStruct(array, size, allocatedSize, numDimensions, canFreeData))


nowcastAlg = ctypes.cdll.LoadLibrary('./codegen/dll/test_func/test_func.dll').test_func

nowcastAlg.argtypes = [ctypes.POINTER(DataStruct), ctypes.c_double, ctypes.POINTER(DataStruct)]
nowcastAlg.restype = None


var1 = [1, 2, 3, 4, 5]
#
# arr = (ctypes.c_double * len(var1))(*var1)

emx_arr = create_EMX_array(var1)


# print(getattr(emx_arr.contents, "data")[1])

retVar = []

retEMX = create_EMX_array3()

print("before retEMX __________________________")
print(getattr(retEMX.contents, "size")[0])
print(getattr(retEMX.contents, "size")[1])

print("\nbefore emx_arr __________________________")
print(getattr(emx_arr.contents, "size")[0])
print(getattr(emx_arr.contents, "size")[1])

nowcastAlg(emx_arr, 3, retEMX)

print("\nafter retEMX __________________________")
print(getattr(retEMX.contents, "size")[0])
print(getattr(retEMX.contents, "size")[1])

print("\nafter emx_arr __________________________")
print(getattr(emx_arr.contents, "size")[0])
print(getattr(emx_arr.contents, "size")[1])

print("\noutput")
for i in (range(getattr(retEMX.contents, "size")[0])):
    print(getattr(retEMX.contents, "data")[i])

