-->COLORS
-makhasch ykouno " \n\t"
" F 220,100,0 \n" → "F 220,100,0"
-makhasch color yt3awad 2 marat
F 220,100,0
F 220,100,0
-makhasch ykoun na9ass F or C
-makhasch ykoun range 9al mn 0 wela ktar mn 255 wkhaso ykoun f range rgb
-makhasch ykoun ktar mn 2 comma f line kamal  wela ktar mn 3 number
-mkhasch ykouno bezaf comma f belasssa khera
-makhassch ykoun space wast number masmou7 ghir 9ebal wela mn ba3d
-example correct
F 220,100,0
C 225,30,0
-example incorrect
F 220,100      (error khass 3 numbers)
C 300,20,10    (error makhsch value tkoun kbar mn 255)
F -1,100,0     (error makahsch  value tkoun negative 9al mn 0)
C 220,100,0,50 (error ando 4 bumbers)
F 200,,,,,,,,,4,3 (error mkahsch ykouno bezaf deyal comma fblassa wahda)

-->TEXTURES
-khass ykoun fih NO, W, E, S ya3ni position deyal player fen khasso ychouf 
-koula (NO, W, E, S) khasso ykoun mara wahda ila t3awad 2 marat khassso ykoun error
-khasso ykoun matbou3 b path se7i7 ila kant chi haja ghalta error
-khas ykoun space bin indentifier w path
-path makahsspich ykoun khawi wela kaybda b space ykoun badi ./
-example correct
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm
-example incorrect
NO               (error path na9asss)
NO ./textures/north.xpm
NO ./textures/other_north.xpm  (error path m3awd)
SO ./not_existing_file.xpm     (path makaynch)

-->MAP
-kankhdmo b 0 (space), 1 (wall), position player (NO, S, W, E)
-khasso  player tkoun ando postion wahda
-khass map tkoun kamla masdouda b 1
- makhsch 0 hedaha mn jami3 jawanib space
-mkahsch tkoun line khawi bin  line deyal map
-example correct
111111
100001
10N001
100001
111111
-example incorrect
111111
100001
10N001
100000   (error machi masdouda b 1)
111111

111111
10N0E1   (error position deyal player m3awda 2 marat)
111111

111111
100201   (error 2 mamnou3 kankhdmo b 0 or 2)
111111

111111

1000N1
111111




wach n9dar nbdal tartib colors
