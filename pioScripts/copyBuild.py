
import shutil
import json

# import zmiennej od PLatformIO
Import("env")


def copy_firmware(source, target, env):
    # Opening JSON file
    f = open("./package.json")
    data = json.load(f)
    VERSION = data["version"]
    NAME = data["name"]
    f.close()
    filename = NAME + "_" + VERSION + ".bin"
    print("PLIK wynikowy/" + filename)
    shutil.copyfile(
        "./.pio/build/" + env["PIOENV"] + "/" + filename, "./release/" + filename
    )
    print("######## SKOPIOWANO BUILD #######")


# dodanie akcji post do builda jaki robi PlatformIo
env.AddPostAction("upload", copy_firmware)
