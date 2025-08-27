import os
from math import ceil
from PIL import Image
import numpy as np


with open("../test/Bitmaps.h", "r") as file:
    lines = file.readlines()[2:]
    for i in range(int(len(lines) / 3)):
        line = lines[i * 3]
        next = lines[i * 3 + 1]
        r = int(next.split()[3][:-1])
        name = next.split()[2].split("(")[0][5:]
        data1 = line[line.find("{") + 1 : line.find("}")].replace(" ", "").split(",")
        data1 = [int(x, 16) for x in data1]
        bits = []
        for byte in data1:
            bits.extend([(byte >> i) & 1 for i in reversed(range(8))])

        data = []
        for i in range(r):
            for j in range(r):
                print(str(bits[j + i * ceil(r / 8) * 8]) + " ", end="")
                data.append(bits[j + i * ceil(r / 8) * 8] * 255)
            print()

        img = Image.frombytes("L", (r, r), bytes(data))
        img.save("key" + name + ".bmp")
        print(name + ".bmp")
