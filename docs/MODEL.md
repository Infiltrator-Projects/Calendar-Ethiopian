# Ethiopian Amete Mihret Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The Ethiopian year begins with Meskerem. Twelve regular months are followed by Pagumen. Amete Mihret counts the era of mercy. Amete Alem counts a creation era that is 5500 labels ahead at the same instant. The choice of era changes the year number without moving the intercalation. This resource uses Amete Mihret for positive underlying years.

Epoch E is day 1724221, the first day of year 1 on the underlying count. Use A(Y)=E+365(Y−1)+floor(Y/4). Years congruent to 3 modulo 4 add a sixth day after the five epagomenal days. The cycle is 1461 days. The last day of the short period is obtained from the next year start minus one.

Form twelve 30-day months and a thirteenth short period. The offset of a valid date is 30(M−1)+D−1. For decoding, find A(Y)≤J<A(Y+1) then divide J−A(Y) by 30. Add one to quotient and remainder to obtain month and day. Use Y with auxiliary 1 for positive years. For Y≤0 return Y+5500 with auxiliary 0. Check the era when reversing the mapping.
