set datafile separator ','
set key off
set autoscale xy

stats ARG1 every ::0::0 using 1 name "Years" nooutput
stats ARG1 every ::0::0 using 2 name "Step" nooutput
set title sprintf("Simulation of %.0f years with {/Symbol D}t = %g s", Years_min, Step_min)

splot ARG1 \
       every 30::1 using  ($8-$2): ($9-$3):($10-$4) with dots, \
    '' every 30::1 using ($14-$2):($15-$3):($16-$4) with dots, \
    '' every 30::1 using ($20-$2):($21-$3):($22-$4) with dots, \
    '' every 30::1 using ($26-$2):($27-$3):($28-$4) with dots, \
    '' every 30::1 using ($32-$2):($33-$3):($34-$4) with dots, \
    '' every 30::1 using ($38-$2):($39-$3):($40-$4) with dots, \
    '' every 30::1 using ($44-$2):($45-$3):($46-$4) with dots, \
    '' every 30::1 using ($50-$2):($51-$3):($52-$4) with dots, \
    '' every 30::1 using ($56-$2):($57-$3):($58-$4) with dots, \
    '' every 30::1 using ($62-$2):($63-$3):($64-$4) with dots
