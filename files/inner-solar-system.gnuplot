set datafile separator ','
set autoscale xy
set size ratio -1

stats ARG1 every ::0::0 using 1 name "Years" nooutput
stats ARG1 every ::0::0 using 2 name "Step" nooutput

set terminal pngcairo size 2000,2000 font "Sans,18"
img_output = sprintf("%s.png", ARG1)
set output img_output

graph_title=sprintf("Simulation of %.0f years with {/Symbol D}t = %g s", Years_min, Step_min)
set title graph_title font "Sans,24"

set label 1 'Mercury' at 0,7.00e10 textcolor linestyle 1
set label 2 'Venus'   at 0,1.03e11 textcolor linestyle 2
set label 3 'Earth'   at 0,1.42e11 textcolor linestyle 3
set label 4 'Mars'    at 0,2.30e11 textcolor linestyle 4
set label 5 'Sun'     at 0,0 offset char 1,0 front textcolor rgb "goldenrod"

# The Sun's diameter is 1.39e6 km; circle size is its radius in meters.
set object 1 circle at 0,0 size 6.95e8 front \
    fillcolor rgb "goldenrod" fillstyle solid 1.0 noborder

plot ARG1 \
       every ::1 using  ($8-$2): ($9-$3) with dots notitle, \
    '' every ::1 using ($14-$2):($15-$3) with dots notitle, \
    '' every ::1 using ($20-$2):($21-$3) with dots notitle, \
    '' every ::1 using ($26-$2):($27-$3) with dots notitle
