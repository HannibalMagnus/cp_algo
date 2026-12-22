import random
n = 15
m = 15
arr = []
dist = []
vis = []
for i in range(20):
    vis.append(False)
    dist.append(0)
def bfs():
    for i in vis:
        vis[i] = False
    for i in dist:
        dist[i] = -1
    queue = [1]
    vis[1] = True
    while queue.size() > 0:
        v = queue[0]
        queue.pop()
        for i in arr:
            if 
    
