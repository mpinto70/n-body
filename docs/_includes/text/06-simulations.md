## Simulations

With CMake's build directory at `build/`, run these 300-year simulations of the inner solar system from the repository
root to compare timesteps of 2 and 20 seconds:

```shell
./build/src/main/exe files/inner-solar-system 300 2 >/tmp/solar-system.2.out
./build/src/main/exe files/inner-solar-system 300 20 >/tmp/solar-system.20.out
```

Generate the corresponding plots with:

```shell
gnuplot -c files/inner-solar-system.gnuplot /tmp/solar-system.2.out 300 2
gnuplot -c files/inner-solar-system.gnuplot /tmp/solar-system.20.out 300 20
```

The `gnuplot` script takes the data file, duration in years, and timestep in seconds, in the same order as the
simulator's configuration file, duration, and timestep. The duration and timestep only set the plot title. The archived
plot labeled 20 seconds may have used a 10-second timestep: the original instructions listed `10` for the simulation and
`20` for the plot label.

<img src="assets/images/solar-system.2.out.png">

<img src="assets/images/solar-system.20.out.png">

Mercury's orbit expands more in the plot labeled 20 seconds than in the plot labeled 2 seconds.
