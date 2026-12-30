# 5000 bps of 3 is a fee of 1 and a net of 2

`fee = floor(gross * rate / 10000)`. The remainder stays in the net.

| Gross | Rate | Fee | Net |
| --- | --- | --- | --- |
| 3 | 5000 | `1` | `2` |
| 39 | 250 | `0` | `39` |
| 40 | 250 | `1` | `39` |

Half of an odd amount is not two equal integers. The first gross that pays a fee at 250 bps is `40`, not `39`. The published example, `10000000000` at 250 bps, divides evenly to `250000000` and hides both of these.

This file does not send a read-only transaction.
