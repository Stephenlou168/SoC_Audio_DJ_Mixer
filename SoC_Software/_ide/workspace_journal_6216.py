# 2025-11-06T20:25:55.375598800
import vitis

client = vitis.create_client()
client.set_workspace(path="SoC_Software")

platform = client.get_component(name="platform")
status = platform.build()

comp = client.get_component(name="app_component")
comp.build()

status = platform.build()

status = platform.build()

comp.build()

vitis.dispose()

