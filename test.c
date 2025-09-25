/* ************************************************************************** */
/*                           TEST CASES VALIDATION                          */
/* ************************************************************************** */

/*
VALID CASES (should pass):
✅ "F 220,100,0"       -> floor_R=220, floor_G=100, floor_B=0
✅ "C 225,30,0"        -> ceiling_R=225, ceiling_G=30, ceiling_B=0
✅ " F 0,255,128 "     -> trimmed and parsed correctly
✅ "F 0,0,0"           -> min values
✅ "C 255,255,255"     -> max values

INVALID CASES (should give errors):
❌ "F 220,100"         -> "Invalid color format - must be R,G,B"
❌ "C 300,20,10"       -> "RGB values must be between 0-255"  
❌ "F -1,100,0"        -> "RGB values must be valid positive numbers"
❌ "C 220,100,0,50"    -> "Invalid color format - must be R,G,B"
❌ "F 200,,,,,4,3"     -> "RGB values must be valid positive numbers"
❌ "F 220,abc,0"       -> "RGB values must be valid positive numbers"
❌ "F 220 100 0"       -> returns 0 (not parsed as color)
❌ "FF 220,100,0"      -> returns 0 (invalid identifier)
❌ "F 220,100,0 extra" -> "Invalid color format - must be R,G,B"
❌ "F 220,100,0\nF 220,100,0" -> "Duplicate floor color"
*/





/*

"NO ./textures/north.xpm"    → Parsed correctly
"SO ./textures/south.xpm"    → Parsed correctly
"WE ./textures/west.xpm"     → Parsed correctly
"EA ./textures/east.xpm"     → Parsed correctly
"  NO  ./textures/north.xpm " → Trimmed and parsed correctly


"NO"                         → "Empty texture path"
"NO ./textures/north.xpm\nNO ./textures/other_north.xpm" → "Duplicate North texture"
"SO ./not_existing_file.xpm" → "Invalid texture path"
"NO./textures/north.xpm"     → Returns 0 (not parsed as texture)
"NO "                        → "Empty texture path"
"NO   "                      → "Empty texture path"
"XX ./path/to/texture.xpm"   → Returns 0 (invalid identifier)
*/
/*
VALID CASES (should pass):
✅ "NO ./textures/north.xpm"    → tex_north = "./textures/north.xpm"
✅ "SO ./textures/south.xpm"    → tex_south = "./textures/south.xpm"
✅ "WE ./textures/west.xpm"     → tex_west = "./textures/west.xpm"
✅ "EA ./textures/east.xpm"     → tex_east = "./textures/east.xpm"
✅ "  NO  ./textures/north.xpm " → trimmed and parsed correctly

INVALID CASES (should give errors):
❌ "NO"                         → "Empty North texture path"
❌ "NO "                        → "Empty North texture path"
❌ "NO   "                      → "Empty North texture path"
❌ "NO ./not_existing_file.xpm" → "Invalid North texture path"
❌ "NO ./textures/north.xpm\nNO ./textures/other_north.xpm" → "Duplicate North texture"

IGNORED CASES (should return 0):
⚪ "NO./textures/north.xpm"     → returns 0 (no space after identifier)
⚪ "XX ./path/to/texture.xpm"   → returns 0 (invalid identifier)
*/












