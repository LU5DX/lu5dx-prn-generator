# Installing voacapl in WSL (Ubuntu 22.04)

An alternative to GitHub Actions, where VOACAP normally runs (see the README). These steps are the ones the
workflow uses, but they have never been run in WSL: correct this file with whatever actually happens.

Build from source (Ubuntu 22.04 may not have the `voacapl` package):

```
sudo apt-get update
sudo apt-get install -y gfortran build-essential automake autoconf git
git clone https://github.com/jawatson/voacapl.git ~/voacapl-src
cd ~/voacapl-src
autoreconf -f -i
./configure
make
sudo make install
makeitshfbc
```

`makeitshfbc` creates `~/itshfbc`. Check with the default deck:

```
voacapl ~/itshfbc
head -40 ~/itshfbc/run/voacapx.out
```

Then, from the repository (in WSL it is under `/mnt/c/Users/lu5dx/Documents/Codigo/lu5dx-prn-generator`):

```
python3 -m prngen.cli generate --name LU --locator GF05 --dest EU
```

To check before the first run: `runner.py` calls `voacapl -s ~/itshfbc prngen.dat prngen.out` and expects both files
in `~/itshfbc/run`. If your voacapl version takes its arguments differently, that is the one line to change.
