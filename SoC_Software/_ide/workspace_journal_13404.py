# 2025-11-22T09:42:22.928567200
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

vitis.dispose()

