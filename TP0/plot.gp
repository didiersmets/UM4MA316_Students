set  title "courbe de la fonction sin(x)/x"
set xlabel "x"
set ylabel "y"
plot "sin.dat" using 1:2 with line title "y=sin(x)/x"