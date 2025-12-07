# 2025-11-22T09:55:18.470293
import vitis

client = vitis.create_client()
client.set_workspace(path="SoC_Software")

platform = client.get_component(name="platform")
status = platform.build()

comp = client.get_component(name="app_component")
comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = comp.clean()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = comp.clean()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

component = client.get_component(name="app_component")

lscript = component.get_ld_script(path="D:\INP\Subject\SoC\SoC_Software\app_component\src\lscript.ld")

lscript.regenerate()

status = platform.build()

comp.build()

vitis.dispose()

