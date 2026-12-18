"""Collect the waterfront sunset scene and verify the archived bytes."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from hashlib import sha256

root = Path(__file__).resolve().parents[1]
files = sorted(path.relative_to(root) for path in (root / "src").iterdir()
               if path.suffix in {".cpp", ".hpp", ".cu", ".cuh"})
files += sorted(path.relative_to(root) for path in (root / "sound").iterdir()
                if path.suffix in {".py", ".cpp"})
files += [Path("Makefile"), Path("nvrtc.py")]
files += [Path("build") / name for name in ("farm.py", "extend.py", "clearance10.py", "clearance10.cpp",
                                          "look10.py", "stills10.py", "check_export.py", "motion13.py",
                                          "noise14.py", "backup13.py")]
assert len(files) == len(set(files))
notes = """Mission Bay to the Ferry Building | Bay Bridge sunset | 58 seconds | 60 fps

Extract the archive on Linux. From the extracted embarcadero directory run
sha256sum -c SHA256SUMS to verify the sources and instructions.

The shot starts at China Basin Park and crosses the Lefty O'Doul Bridge.
It passes Oracle Park, South Beach Harbor, Pier 40, Bayside Village, the
Bay Bridge, Hills Plaza and Rincon Park. It ends in the plaza at the Ferry
Building. The 2.53 km route accelerates between the main views.
The shot uses a late-June sunset over the city to the west-northwest.
The tower clock reads 8:26 pm. The camera follows a smoothed path with
independent easing on its pan, tilt and angle of view. The original
architecture, shop layouts and crowd movements are approximations.

At O'Doul Gate the letters are generated as solid red channel sections
with twin warm strips in src/marquee.cpp. The arch is in src/mays.cpp.
The secondary signs are in src/ballpark.cpp and src/second.cpp. The
Salesforce Tower profile is in src/skyline.cpp. The glass curtain wall
tapers into a steel crown with a perforated aluminum screen. At this
distance the perforations are smaller than a pixel. The shader averages
their transmission in src/material.cuh.

From 44 to 47 seconds the camera turns east over the channel. The
400 m ship in src/boats.cpp (oaklandCarrier) moves at 5.32 m/s on the
playback clock. It passes about 1.8 km from the seawall, in front of the
Oakland port cranes. Its wake follows the hull in src/water.cuh. The
ship's placement is a composition choice. It follows an illustrative
course toward Oakland.

src/optics.cu integrates sunlight through two procedural cloud layers.
The scrambled Sobol sampler in src/trace.cuh and adaptive pass in
src/ray.cu reduce lighting noise. src/develop.cpp filters remaining
variation using local surface colour and sampling variance. The default
GRAIN setting is zero.

Build requirements

An NVIDIA driver with CUDA 12.8 support and OptiX, GNU C++20, GNU make,
Linux CUDA driver library, zlib development headers, FFTW single precision,
FFmpeg and ffprobe are required. Use a Python virtual environment for the
audio and inspection packages. The local build used Python 3.14.4.

python3 -m pip install --target lib/cuda nvidia-cuda-runtime-cu12==12.8.90 nvidia-cuda-nvcc-cu12==12.8.93 nvidia-cuda-nvrtc-cu12==12.8.93
git clone https://github.com/NVIDIA/optix-dev.git lib/optix
git -C lib/optix checkout 50021ea0af6d41609a97777ceebbdf1e1d34efe7
python3 -m pip install numpy==2.4.6 pandas==3.0.3 scipy==1.17.1 pillow==12.1.1
make -j4
mkdir -p frames sound/tracks
FPS=60 ANGLE=208 ADAPT=192 ./walk frames 2764 2764 1920 64

The example renders the ship at 46.07 seconds. The arguments are the
output directory, inclusive first and last frames, width and samples per
pixel. For local tests, the renderer reads ROSE and CLOUDS for the sky
(defaults 0.949 and -0.009), ELEV for solar elevation in degrees (1.07)
and EXP for exposure (2.63). The full sequence runs from frame 0 to 3479.
Use an empty directory when the scene changes. Set SKIP=1 to skip existing
frames.

Optional sampling check at the lawn, O'Doul Gate and the Ferry Building

FPS=1000000 ANGLE=3466666.7 ADAPT=192 FRAMES=0,1,11900000,11900001,57970000,57970001 ./walk pairs 0 1 1920 64
python3 build/noise14.py pairs

Each pair uses independent samples one microsecond apart, with the same
shutter duration as the master. The report measures RMS luminance noise
in 8-bit code values.

Camera and audio timing

src/scene.cpp sets the playback-time view and maps elapsed time to scene
time with wharf::sceneTime, starting at 140 and ending near 336.65.
src/wharf.hpp sets the shot duration. sound/motion.cpp writes the listener,
pedestrian, road, rail, bike and bridge positions into sound/*.csv.
The sound generators use the exported scene clock to place events and
keep their natural durations on the 58-second playback clock.

python3 build/extend.py
python3 build/clearance10.py
python3 build/motion13.py
python3 sound/ballpark.py
python3 sound/chant.py
python3 sound/bay.py
python3 sound/people.py
python3 sound/streets.py
python3 sound/mix.py

The first command compiles and runs the motion exporter and checks the
route. The clearance report uses ID 0 for camera contacts. The latest
check reports 23 pedestrian contacts with fixtures and zero camera
contacts. The last command combines the
generated layers in sound/tracks into sound/master.wav at 48 kHz stereo.

Render, assemble and validate the 1920 by 1080 master

Use an authenticated Modal account and the Modal SDK. A separate Python
3.12 environment was used for the GPU render. Run the following commands
from the project root with the completed sound/master.wav.

python3.12 -m venv build/modal-env
build/modal-env/bin/python -m pip install modal==1.6.4
build/modal-env/bin/python build/farm.py 0 3479 build/route15 --master --chunk 72 --workers 48 --gpu L40S A10G A10 --resume
python3 build/check_export.py build/route15/review.mp4 1920 58
python3 build/look10.py build/route15/review.mp4 --scan

The renderer takes 64 base samples per pixel and up to 192 additional
samples in groups of 32. To render while editing the sound, first add
--picture-only to the farm command.
Then run the command as printed to reuse the verified 72-frame ranges and
attach the stereo mix. Use a new output directory after changing geometry,
camera or sampling. The final range has 24 frames. The export checker
validates timing, color and format, then decodes the entire movie.
The optional stills10.py inspection tool uses opencv-python-headless 4.11.0.86.

Reference notes

The renderer creates geometry, materials, lighting and motion from code.
The sound scripts synthesize every layer. These visual references guided
proportions, location, planting, transit details and street elevations.
The source package includes the procedural scene and build tools.

O'Doul Gate lettering, enamel channels and supporting arch
https://kaciecrispphotography.com/cityscapes/photo/1027605/22811752/oracle-park-o-doul-gate-with-iconic-statue
https://yayimages.com/55488156/oracle-park-entrance-sign-for-home-of-the-san-francisco-giants-at-odoul-gate-with-logo.html

Salesforce Tower floor widths, facade and crown
https://wcee.nicee.org/wcee/article/17WCEE/2k-0001.pdf
https://pcparch.com/work/salesforce-tower

Container ship proportions and Port of Oakland approach
https://www.apparelnews.net/photos/2020/apr/16/121784/
https://sfbarpilots.com/piloting-a-megaship-record-setting-msc-anna-arrives-in-san-francisco-bay/

Sun position, sunset color and cloud references
https://www.timeanddate.com/sun/usa/san-francisco?month=6
https://patch.com/california/san-francisco/pink-embarcadero-sunset-photo-day
https://www.explorest.com/places/california/san-francisco/oracle-park-giants-promenade-mccovey-cove-oakland-bay-bridge-skyline-view-from-willie-mccovey-statue

Agriculture Building, Ferry Plaza and the inland office buildings
https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=37.79436%2C-122.3927&heading=338&pitch=13&fov=86
https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=37.794354,-122.392728&heading=273&pitch=16&fov=78

China Basin Park, landscape plan, sections and photographs
https://www.scapestudio.com/projects/china-basin-park
https://www.sfport.com/sites/default/files/CBP%20-%20Port%20DAC%20Exhibits.pdf

Mission Rock, Visa and The Canyon
https://www.henninglarsen.com/projects/mission-rock-and-visa-building
https://www.mvrdv.com/projects/423/the-canyon

SFMTA, Third Street bikeway and Muni light rail
https://www.sfmta.com/projects/third-street-bridge-bikeway-connection
https://www.sfmta.com/blog/100-and-counting-more-new-trains-join-sfmta-fleet

Street View sightlines at the Portwalk, Bayside Village, Brannan, Hills Plaza,
Folsom and the Ferry Building
https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=37.777928%2C-122.388707&heading=58&pitch=3&fov=89
https://www.google.com/maps/@?api=1&map_action=pano&pano=Yjhn8FKgZFe_mW7FQ884pg&heading=262&pitch=6&fov=70
https://www.google.com/maps/@?api=1&map_action=pano&pano=kbPiTNAIAziu70Z7KIlmaQ&heading=259&pitch=6&fov=78
https://www.google.com/maps/@?api=1&map_action=pano&pano=ZTJtdkd8E4KXHHEH5NAuNQ&heading=232&pitch=12&fov=90
https://www.google.com/maps/@?api=1&map_action=pano&pano=FtF0AEVILCu_AlcNaAzCQw&heading=231&pitch=25&fov=84
https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=37.795447%2C-122.393976&heading=54&pitch=21&fov=86
"""

contents = {str(path): (root / path).read_bytes() for path in files}
contents["RESTORE.txt"] = notes.encode()
checksums = "".join(f"{sha256(data).hexdigest()}  {name}\n" for name, data in contents.items())
contents["SHA256SUMS"] = checksums.encode()
target = root / "Embarcadero-Sunset-15-Source.zip"
with ZipFile(target.with_suffix(".part"), "w", compression=ZIP_DEFLATED, compresslevel=9) as archive:
    for name, data in contents.items():
        archive.writestr("embarcadero/" + name, data)
with ZipFile(target.with_suffix(".part")) as archive:
    assert archive.testzip() is None
    assert len(archive.namelist()) == len(contents)
    for name, data in contents.items():
        assert archive.read("embarcadero/" + name) == data, name
    for path in files:
        assert (root / path).read_bytes() == contents[str(path)], path
    print(f"Verified {len(files)} source files, rebuild notes and manifest")
target.with_suffix(".part").replace(target)
