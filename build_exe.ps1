# Build GUI and CLI standalone EXEs
# GUI (windowed):
#   pyinstaller --onefile --noconsole --name info_block_editor_gui info_block_editor.py
# CLI (console):
#   pyinstaller --onefile --console --name info_block_editor_cli info_block_editor.py

pyinstaller --onefile --noconsole --name info_block_editor_gui info_block_editor.py
pyinstaller --onefile --console --name info_block_editor_cli info_block_editor.py
