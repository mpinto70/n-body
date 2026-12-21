# Multiparticle gravity system

Please, visit the [documentation](https://mpinto70.github.io/n-body/)

Inspired by [these articles](https://wordpress.com/read/blogs/158040751/posts/26)

## Preview the documentation locally

The site in `docs/` uses Jekyll. You'll need Ruby, Bundler, Python 3, and a C compiler and Ruby headers for gems with
native extensions. On Ubuntu with Ruby 3.3, install the build tools and matching headers if they're missing:

```shell
sudo apt install build-essential ruby3.3-dev
```

From the repository root, build and serve the site. `BUNDLE_PATH` keeps gem installs in your home directory so Bundler
doesn't need `sudo`. If your system names the command `bundle3.3`, use that instead of `bundle`.

```shell
cd docs
export BUNDLE_PATH="$HOME/.local/share/n-body-docs/gems"
bundle install
bundle exec jekyll build
python3 -m http.server 8000 --bind 127.0.0.1 --directory _site
```

Open [http://127.0.0.1:8000/](http://127.0.0.1:8000/). After editing the docs, rerun `bundle exec jekyll build` from
`docs/` with the same `BUNDLE_PATH`, then refresh the page.

If Bundler tries to install an obsolete version such as 1.17.3, move the ignored `docs/Gemfile.lock` out of `docs/` as a
backup and rerun `bundle install` to generate a fresh lockfile.

## How to get solar system information

According to [this post](https://www.physicsforums.com/threads/current-velocities-of-planets.114165/) you can obtain
solar system bodies information by sending an email to `horizons@ssd.jpl.nasa.gov` with subject **job** and content:

```text
!$$SOF
EMAIL_ADDR = ''
START_TIME = '2006-Mar-13 17:30:58'
STOP_TIME = '2006-Mar-13 17:30:59'
TABLE_TYPE = 'Vector'
REF_PLANE = 'Ecliptic'
CENTER = '@010'
COMMAND = '199'
!$$EOF
```

| Planet  | Command | Position (col) | Velocity (col) |
| ------- | ------: | :------------: | :------------: |
| Sun     |     010 |     2 3 4      |     5 6 7      |
| Mercury |     199 |     8 9 10     |    11 12 13    |
| Venus   |     299 |    14 15 16    |    17 18 19    |
| Earth   |     399 |    20 21 22    |    23 24 25    |
| Mars    |     499 |    26 27 28    |    29 30 31    |
| Jupiter |     599 |    32 33 34    |    35 36 37    |
| Saturn  |     699 |    38 39 40    |    41 42 43    |
| Uranus  |     799 |    44 45 46    |    47 48 49    |
| Neptune |     899 |    50 51 52    |    53 54 55    |
| Pluto   |     999 |    56 57 58    |    59 60 61    |
| Charon  |     901 |    62 63 64    |    65 66 67    |
