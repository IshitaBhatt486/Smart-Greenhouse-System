# Report source

`report.tex` is the LaTeX version of `../Report_SmartGreenhouseSystem.pdf`.

**Build it on your computer** (needs [MiKTeX](https://miktex.org/) or TeX Live):

```bash
latexmk -pdf report.tex
```

**Or online:** zip this folder and choose New project → Upload project in [Overleaf](https://www.overleaf.com/).

What differs from the PDF:

- The DHT22 frame is described as two 16-bit values in tenths, with a sign bit. The PDF described the older DHT11 layout.
- There is a new section with the firmware's test results.
- Section numbers are made by LaTeX, because VII and VIII appeared twice.
- The LCD figure is left out: it showed the pixels of a colour screen, not of a character display.
- Student numbers and the long code listing are left out. The code is in `ProjectFiles/`.
