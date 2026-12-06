set title "Comparison of sorting algorithms"

set xlabel "Array size N"
set ylabel "Execution time (s)"

set logscale x
set logscale y

set grid
set key top left

plot "bubble_sorting.dat" using 1:2 with linespoints title "Bubble sort", \
     "insertion_sorting.dat" using 1:2 with linespoints title "Insertion sort", \
     "merge_sorting.dat" using 1:2 with linespoints title "Merge sort"

pause -1
