# The maths

The [report](../reports/latex/report.tex) has the same formulas with more background.

## Reading the DHT22

It sends five bytes. Values are in tenths, and the top bit of the temperature is its sign:

$$RH = \frac{256b_0+b_1}{10}, \qquad |T| = \frac{256(b_2 \bmod 128)+b_3}{10}, \qquad b_4 = (b_0+b_1+b_2+b_3) \bmod 256$$

**The mistake that cost 65% of the readings:** the original compared $b_4$ with the full sum. For 55.0% and 24.5 °C the bytes are 2, 38, 0, 245, the sum is 285 and $b_4 = 285-256 = 29$. Only sums below 256 passed.

## One wrong value must not raise an alert

The median of the last five readings ignores up to two wild ones. An average would move with each of them: four times 25 °C and once 80 °C has the mean 36 °C and the median 25 °C.

## A threshold with a margin

$$s_k = \begin{cases}1 & x_k > \theta\\ 0 & x_k < \theta - m\\ s_{k-1} & \text{otherwise}\end{cases}$$

Inside the margin nothing changes. In a simulated week that cut the switches of the temperature alert from 580 to 18, where 14 is ideal.

## Judging the alerts

$$\text{precision}=\frac{\text{right alerts}}{\text{all alerts}}, \qquad \text{recall}=\frac{\text{right alerts}}{\text{all moments that needed one}}$$

The margin keeps an alert on a little longer, so precision falls from 99.1% to 92.5% while recall rises to 100%. For plants, warning too long is better than not at all.

## Analog sensors

$$V = \frac{N}{4095}V_{ref}$$

The LDR and the gas sensor each form a voltage divider with a fixed resistor. The code compares the raw number $N$, because without calibration only the change means something.
