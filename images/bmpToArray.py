import os
from math import ceil
from PIL import Image
import numpy as np

bmp_files = [f for f in os.listdir(".") if f.lower().endswith(".bmp")]

with open("../test/Bitmaps.h", "w") as file:
    with open("../test/KeyFunctionImageMap.h", "w") as mapFile:
        file.write("#pragma once\n")
        file.write('#include "Image.h"\n')

        mapFile.write("#pragma once\n")
        mapFile.write('#include "KeyFunction.h"\n')
        mapFile.write('#include "Bitmaps.h"\n')
        mapFile.write("inline const Image& GetKeyFunctionImage(KeyFunction f) {\n")
        mapFile.write("switch (f) {\n")

        for bmp_file in bmp_files:
            image = Image.open(bmp_file).convert("L")
            image_array = np.array(image)
            height, width = image_array.shape

            base_name = os.path.splitext(bmp_file)[0]
            var_name = base_name.replace("-", "_").replace(" ", "_")
            is_key = False
            if var_name.startswith("key"):
                var_name = var_name[3:]
                is_key = True

            num_count = width * ceil(height / 8)
            file.write(f"extern const Image image{var_name};\n")
            if is_key:
                mapFile.write(f"case KeyFunction::{var_name}: return image{var_name};")
        mapFile.write("default: return imageDefault;}}\n")

with open("../test/Bitmaps.cpp", "w") as file:
    file.write('#include "Bitmaps.h"\n')

    for bmp_file in bmp_files:
        image = Image.open(bmp_file).convert("L")
        image_array = np.array(image)
        height, width = image_array.shape

        base_name = os.path.splitext(bmp_file)[0]
        var_name = base_name.replace("-", "_").replace(" ", "_")
        is_key = False
        if var_name.startswith("key"):
            var_name = var_name[3:]
            is_key = True

        num_count = width * ceil(height / 8)
        arrayString = f"const uint8_t image{var_name}RawData[{num_count}] = {{"

        for i in range(height):
            for j in range(ceil(width / 8)):
                arrayString += "0b"
                for k in range(7, -1, -1):
                    pixel = 0
                    if j * 8 + k < width:
                        pixel = image_array[i][j * 8 + k] > 128
                    arrayString += str(int(pixel))
                arrayString += ","
            arrayString += "\n"

        arrayString = arrayString[:-1]
        arrayString += "};\n"

        file.write(arrayString)
        file.write(
            f"const Image image{var_name}(image{var_name}RawData, {width}, {height});\n\n"
        )
