# SaturnTRIPLib

This is a passion project that I work on in my spare time, named TRIPlib after the SH-3 accelerator card that Sega was working on for the Saturn. The SH1 was originally intended to be the main processor for a console, before Sega decided it was too weak to compete in the 3D gaming landscape. That always bugged me though, because if we have this powerful extra CPU in our system, which uses pretty much the same instruction set as the main ones, why is it just sitting around only used for security? Made sense in the 90s I guess but not really today now that everyone's got a saroo or a modchip. Hopefully some homebrew dev can find a use for this. Offloading something heavy like environmental mapping (in software like sonic R did it) or real time lighting comes to mind.

![Spherical Rendering Engine with some lighting. This is seriously all happening on the CD block](https://github.com/klattalytic-converter/SaturnTRIPLib/blob/main/SH1%20Demo%20Showoffs/SphericalPrimitiveRenderingAndShading.gif)

This won't work on real hardware unless your system has a modchip, or you find some other way through a dev boot disk or Satiator.

Despite the name, I don't know if a fully usable library will ever be released, but that is the goal. For now this is more of a hypothetical. I want to see what this 32 bit monster can do now that we have access to the CD block.
