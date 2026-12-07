import numpy as np
import math

with open('./data/IDs.txt', 'r') as file:
    ids = [int(line.strip()) for line in file if line.strip()]


totals = {}
for id in ids:
    if id not in totals:
        totals[id] = 0

    totals[id] += 1


sortedIDs = sorted(totals.items(), 
              key=lambda x: x[1],
              reverse=True)

#print(sortedIDs)

top3 = sortedIDs[:3]

#print(top3)

bottom3 = sortedIDs[-3:]

#print(bottom3)


top3Prod = math.prod(item[0] for item in top3)
bottom3Prod = math.prod(item[0] for item in bottom3)

print("Top 3: ", top3Prod)
print("Bottom 3: ", bottom3Prod)



