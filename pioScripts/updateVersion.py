# skrypt wywoływany przed build.
# ustawia wlaściwą wersję kodu oraz builda z package.json

import json
import fileinput
import sys

Import("env")


def replaceAll(file, searchExp, replaceExp):
    pos = 0
    for line in fileinput.input(file, inplace=1):
        if searchExp in line:
            if pos == 0:
                line = replaceExp
                pos += 1
        sys.stdout.write(line)


# Opening JSON file
f = open("./package.json")

# returns JSON object as
# a dictionary
data = json.load(f)

# Iterating through the json
# list
VERSION = data["version"]
NAME = data["name"]
f.close()

# zmiana versji w kodzie
replaceAll(
    "./src/config/config.h", "DEV_VERSION", '#define DEV_VERSION "' + VERSION + '";\n'
)

# zmiana nazwy builda
env.Replace(PROGNAME=NAME+"_"+ VERSION)

print("\n")
print(" ######## Ustawiono wersję builda:"+NAME +"_"+ VERSION + "####### \n")
print("\n")
