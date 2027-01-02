# Picture of the startup screen

`make_pictures.py` in `external/SPARK3D/scripts/startup_pictures` makes `app/startup/house.jpg` from the list here. Its README says what it needs, and explains the values.

```
cmake --build BUILD --target spark3d_startup_part
python3 external/SPARK3D/scripts/startup_pictures/make_pictures.py BUILD/external/SPARK3D/scripts/startup_pictures/spark3d_startup_part app/startup --pictures scripts/startup_pictures/pictures.json
```

The house is made by `house.cpp` there, which is in SPARK3D from the version after 2027.1.1. `symbol.svg` and `name.svg` come from `scripts/make_icons.py`. Make the picture again when the logo changes.
