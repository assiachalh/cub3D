
/*
VALID CASES (should pass):
✅ "F 220,100,0"       -> floor_R=220, floor_G=100, floor_B=0
✅ "C 225,30,0"        -> ceiling_R=225, ceiling_G=30, ceiling_B=0
✅ " F 0,255,128 "     -> trimmed and parsed correctly---
✅ "F 0,0,0"           -> min values
✅ "F 0,     0,0"           -> min values-------
✅ "F              0,0,0"           -> min values-------
✅ "C 255,255,255"     -> max values

INVALID CASES (should give errors):
❌ "F 220,100"         -> "Invalid color format - must be R,G,B"
❌ "C 300,20,10"       -> "RGB values must be between 0-255"  
❌ "F -1,100,0"        -> "RGB values must be valid positive numbers"
❌ "C 220,100,0,50"    -> "Invalid color format - must be R,G,B"
❌ "F 200,,,,,4,3"     -> "RGB values must be valid positive numbers"
❌ "F 220,abc,0"       -> "RGB values must be valid positive numbers"
❌ "F 220,a0,0"       -> "RGB values must be valid positive numbers"
❌ "F 220 100 0"       -> returns 0 (not parsed as color)
❌ "FF 220,100,0"      -> returns 0 (invalid identifier)
❌ "F 220,100,0 extra" -> "Invalid color format - must be R,G,B"
❌ "F 220,100,0\nF 220,100,0" -> "Duplicate floor color" --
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
























int parse_colors(t_cub *cub, char *line)
{
    char    *trim_line;
    char    **rgb_parts;
    char    identifier;
    int     r, g, b;
    int     i;

    if (!line || !*line)
        error_exit("Empty color line");

    // Trim full line
    trim_line = ft_strtrim(line, " \t\n");
    if (!trim_line || !*trim_line)
    {
        free(trim_line);
        error_exit("Empty color line after trim");
    }

    // Identifier (F or C)
    identifier = trim_line[0];
    if (identifier != 'F' && identifier != 'C')
    {
        free(trim_line);
        error_exit("Invalid color identifier (must be F or C)");
    }

    // Extract the part after identifier
    char *color_str = ft_strtrim(trim_line + 1, " \t");
    free(trim_line);
    if (!color_str || !*color_str)
    {
        free(color_str);
        error_exit("Missing RGB values");
    }

    // Count commas
    if (count_commas(color_str) != 2)
    {
        free(color_str);
        error_exit("Invalid color format - expected R,G,B");
    }

    // Split
    rgb_parts = ft_split(color_str, ',');
    free(color_str);
    if (!rgb_parts)
        error_exit("Memory allocation failed");

    // Must have exactly 3 parts
    i = 0;
    while (rgb_parts[i])
        i++;
    if (i != 3)
    {
        free_split(rgb_parts);
        error_exit("Invalid color format - expected exactly 3 values");
    }

    // Validate each part
    for (i = 0; i < 3; i++)
    {
        char *p = ft_strtrim(rgb_parts[i], " \t"); // allow trim inside
        free(rgb_parts[i]);
        rgb_parts[i] = p;

        if (!rgb_parts[i] || !*rgb_parts[i])
        {
            free_split(rgb_parts);
            error_exit("Empty RGB value");
        }
        if (!is_valid_number_string(rgb_parts[i]))
        {
            free_split(rgb_parts);
            error_exit("RGB values must be numeric");
        }
    }

    // Convert
    r = ft_atoi(rgb_parts[0]);
    g = ft_atoi(rgb_parts[1]);
    b = ft_atoi(rgb_parts[2]);

    free_split(rgb_parts);

    // Range check
    if (!validate_rgb(r, g, b))
        error_exit("RGB values must be between 0 and 255");

    // Duplicate check
    if (identifier == 'F')
    {
        if (cub->found_floor)
            error_exit("Duplicate floor color");
        cub->floor_R = r;
        cub->floor_G = g;
        cub->floor_B = b;
        cub->found_floor = 1;
    }
    else
    {
        if (cub->found_ceiling)
            error_exit("Duplicate ceiling color");
        cub->ceiling_R = r;
        cub->ceiling_G = g;
        cub->ceiling_B = b;
        cub->found_ceiling = 1;
    }

    return 1;
}
