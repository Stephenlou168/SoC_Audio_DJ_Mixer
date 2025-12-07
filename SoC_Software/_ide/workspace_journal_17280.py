# 2025-11-06T14:01:11.508969700
import vitis

client = vitis.create_client()
client.set_workspace(path="SoC_Software")

advanced_options = client.create_advanced_options_dict(dt_overlay="0")

platform = client.create_platform_component(name = "platform",hw_design = "$COMPONENT_LOCATION/../../SoC_Project/SoC_test_wrapper.xsa",os = "standalone",cpu = "ps7_cortexa9_0",domain_name = "standalone_ps7_cortexa9_0",generate_dtb = False,advanced_options = advanced_options,compiler = "gcc")

comp = client.create_app_component(name="app_component",platform = "$COMPONENT_LOCATION/../platform/export/platform/platform.xpfm",domain = "standalone_ps7_cortexa9_0")

comp = client.get_component(name="app_component")
status = comp.import_files(from_loc="", files=["C:\Users\STEPHEN\Downloads\sources_lab_unified (1)\sources_lab_unified\main.c", "C:\Users\STEPHEN\Downloads\sources_lab_unified (1)\sources_lab_unified\audio_fun.c", "C:\Users\STEPHEN\Downloads\sources_lab_unified (1)\sources_lab_unified\audio_fun.h", "C:\Users\STEPHEN\Downloads\sources_lab_unified (1)\sources_lab_unified\timer_ps.c", "C:\Users\STEPHEN\Downloads\sources_lab_unified (1)\sources_lab_unified\timer_ps.h"])

platform = client.get_component(name="platform")
status = platform.build()

comp = client.get_component(name="app_component")
comp.build()

status = platform.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

vitis.dispose()

