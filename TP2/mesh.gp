set size ratio -1

set xlabel "x"
set ylabel "y"

unset key

set multiplot layout 1,2

set title "Mesh 1"
plot "mesh1.dat" using 1:2 with lines

set title "Mesh 2"
plot "mesh2.dat" using 1:2 with lines

unset multiplot

pause -1