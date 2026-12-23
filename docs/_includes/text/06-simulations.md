## Simulations

With CMake's build directory at `build/`, run these 300-year simulations of the inner solar system from the repository
root to compare timesteps of 2 and 20 seconds:

```shell
./build/src/main/exe files/inner-solar-system 300 2 >/tmp/solar-system.2.out
./build/src/main/exe files/inner-solar-system 300 20 >/tmp/solar-system.20.out
```

Generate the corresponding plots with:

```shell
gnuplot -c files/inner-solar-system.gnuplot /tmp/solar-system.2.out
gnuplot -c files/inner-solar-system.gnuplot /tmp/solar-system.20.out
```

Both plotting scripts take only the data file. They read the duration in years and timestep in seconds from its first
CSV row (for example, `300,2`) for the title and plot the remaining trajectory rows. Regenerate older data files that
lack this row before plotting them with these scripts.

The archived plot labeled 20 seconds may have used a 10-second timestep: the original instructions listed `10` for the
simulation and `20` for the plot label.

<img src="assets/images/solar-system.2.out.png">

<img src="assets/images/solar-system.20.out.png">

Mercury's orbit expands more in the plot labeled 20 seconds than in the plot labeled 2 seconds.
