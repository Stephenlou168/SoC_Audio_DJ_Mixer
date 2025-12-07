# 2025-11-24T08:24:49.281660900
import vitis

client = vitis.create_client()
client.set_workspace(path="SoC_Software")

platform = client.get_component(name="platform")
status = platform.update_hw(hw_design = "$COMPONENT_LOCATION/../../SoC_Project/SoC_test_wrapper.xsa")

comp = client.get_component(name="app_component")
status = comp.import_files(from_loc="C:\Users\STEPHEN\Documents\Zybo KYPD Lib\petalinux-zybo-z7-20-288a82189627b619fec6c721f2e9829534ca7206\petalinux-zybo-z7-20-288a82189627b619fec6c721f2e9829534ca7206\hw\repo\vivado-library\ip\Pmods\PmodKYPD_v1_0\drivers\PmodKYPD_v1_0\src", files=["PmodKYPD.c", "PmodKYPD.h"], dest_dir_in_cmp = "app_component")

status = platform.build()

comp = client.get_component(name="app_component")
comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.update_hw(hw_design = "$COMPONENT_LOCATION/../../SoC_Project/SoC_test_wrapper.xsa")

status = platform.build()

status = platform.build()

comp.build()

vitis.dispose()

