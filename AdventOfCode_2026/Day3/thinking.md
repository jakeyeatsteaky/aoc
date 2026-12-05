
# Mapping Corner-Tree Grids
Input: a map of all the trees in the area
```
# --> tree
. --> ground
```
output: The number of times 4 trees occur exactly at the 4 corners of a square grid

Example map containing 2 squares
```
#...#..
.......
..#...#
.......
#...#..
.......
..#...#
```

Example map containing 30 squares:
```
#####
#####
#####
#####
#####
```

### Brute force Part 1
Let "tree-square-N" refer to the case in which 4 trees occur in the corners of a grid of size N

At every cell (x,y), check for the existence of a tree-square-N, from N = 1..maxSquareLength

maxSquare length refers to min(mapWidth, mapHeight) - (N)
Ex: 
Start at 0,0 
N = 1
maxSquareLength = (min (10,12) ) - (1) --> 10 - 1 = 9
So we will search from 1..9

At every square, we check expanding squares
an expanding square is the following 4 points: (X,Y) -- (X+N, Y) -- (X+N, Y+N) -- (X, Y+N)
where N = the expansion factor. 

expansion factor is determined by to lower of the two:  dist(x,mapWidth), dist(y,mapHeight)


From an arbitrary point:
4,5 
dist(X, mapWidth) = 4 --> 10 == 6
dist(Y, mapHeight) = 5 --> 12 == 7  
expansion factor = 6.  Does this make sense? Yes, because the biggest square possible from that point is XY + 6 i.e. Terminal corner is 9,A

so we're starting at 0,0 and EXPANDING outward to the max square possible (i.e. the min between the width and height). 

So we need to loop through every point in the grid (O(N^2)). And at each point we need to check expanding squares up to ExpansionFactor times

Another example point: 1,8
dist(X, mapWidth) = 1 --> 10 == 9
dist(Y, mapHeight) = 8 --> 12 = 4   so N goes from 1 to 4

Some pseudocode:
for every x
for every y
get expansionFactor
at every point:
  check for expanding squares from N = 1 to expansionFActor


lets say the map is 10x12 characters.  
```
  0  1  2  3  4  5  6  7  8  9
0 .  .  .  .  .  .  .  .  .  .   
1 .  .  .  .  .  .  .  .  .  .  
2 .  .  .  .  .  .  .  .  .  .  
3 .  .  .  .  .  .  .  .  .  .  
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .  

N = 

N  x  |  y   -> check x,y - x+N,y - x+N, y+N - x, y+N                                   
1  0     0   -> check 0,0 - 1,0 - 1,1 - 0,1          
2  0     0   -> check 0,0 - 2,0 - 2,2 - 0,2         
.                               
.         
.         
9  0     0   -> check 0,0 - 9,0 - 9,9 - 0,9         

### Part 2
Now rotate squares are allowed:

This contains 6 squares
  0  1  2  3  4  5  6
0 .  .  #  .  .  .  .
1 .  .  .  .  #  .  .
2 .  #  .  .  .  .  #
3 .  .  .  #  .  .  .
4 #  .  .  .  .  #  .
5 .  .  #  .  .  .  .
6 .  .  .  .  #  .  .
```
### Part 2 

presumably, we can use the same brute force algorithm, but in addition to checkForExpandingSquares
we have to checkForRotatedSquares

What are the coordinates of a rotated square:
(2,0) -- (4,1) -- (3,3) -- (1,2)

### main algorithm -- skew factor and clockwise rotation
lets say the map is 10x12 characters.  
```
  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  #  .  .  .  .   walk --> x,y --> right2 down0 --> down2 left0 --> left2 up0 
1 .  .  .  .  .  .  .  .  .  .   SKEWFACTOR 0
2 .  .  .  #  .  #  .  .  .  .  
3 .  .  .  .  .  .  .  .  .  .  
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .  

  0  1  2  3  4  5  6  7  8  9  walk --> x,y --> right2 down1, down2 left1, left2 up1
0 .  .  .  #  .  .  .  .  .  .   SKEWFACTOR 1
1 .  .  .  .  .  #  .  .  .  .  
2 .  .  #  .  .  .  .  .  .  .  
3 .  .  .  .  #  .  .  .  .  .  
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .  

  0  1  2  3  4  5  6  7  8  9  walk --> x,y --> right1 down2, down1 left2, left1 up2
0 .  .  .  #  .  .  .  .  .  .   SKEWFACTOR 2
1 .  #  .  .  .  .  .  .  .  .  
2 .  .  .  .  #  .  .  .  .  .  
3 .  .  #  .  .  .  .  .  .  .  
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .  

  0  1  2  3  4  5  6  7  8  9  walk --> x,y --> right0 down2, down0 left2, left0 up2
0 .  #  .  #  .  .  .  .  .  .   
1 .  .  .  .  .  .  .  .  .  .  
2 .  #  .  #  .  .  .  .  .  .  This one shouldn't be necessary since its already covered
3 .  .  .  .  .  .  .  .  .  .  by the checkForExpandingSquares
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  . 
```

so at every given point where N > 1 we perform a walk + skewfactor

walks always go in the order of right -- down -- left -- up 
skew factor is either 1,2 

At every point check N w/ skewfactor1 and skewfactor2

bounds checking might be tricky 
a skew factor of 1 will go LEFT of X by 1
a skew factor of 2 will go LEFT of X by 2
but any skewfactor will only go BELOW y by 1

So before checking skewfactor we can ensure that x-2 and y-1 are within bounds, if not, we just skip

Is the skewFactor relative to the size of the square?

So for expansionFactor == 3
the skew factor would be 
```
3 0 (omit)
3 1
2 2 
1 3
3 0 (omit)

2 0
2 1 
1 2 
0 2
```

So the algorithm looks like

expansionFactor 1
-1  +1
-1  +1 until skewFactor == expansionFactor

```
  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  #  .  .  .   walk --> x,y --> right3 down0 --> down3 left0 --> left3 up0 
1 .  .  .  .  .  .  .  .  .  .   SKEWFACTOR 0
2 .  .  .  .  .  .  .  .  .  .  
3 .  .  .  #  .  .  #  .  .  .  
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .  

  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  .  .  .  .   walk --> x,y --> right3 down1 --> down3 left1 --> left3 up1 
1 .  .  .  .  .  .  #  .  .  .   SKEWFACTOR 0
2 .  .  .  .  .  .  .  .  .  .  
3 .  .  #  .  .  .  .  .  .  .  
4 .  .  .  .  .  #  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  . 

  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  .  .  .  .   walk --> x,y --> right2 down2 --> down2 left2 --> left2 up2 
1 .  .  .  .  .  .  .  .  .  .   SKEWFACTOR 0
2 .  #  .  .  .  #  .  .  .  .  
3 .  .  .  .  .  .  .  .  .  .  
4 .  .  .  #  .  .  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .

  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  .  .  .  .   walk --> x,y --> right1 down3 --> down1 left3 --> left1 up3 
1 #  .  .  .  .  .  .  .  .  .   SKEWFACTOR 0
2 .  .  .  .  .  .  .  .  .  .  
3 .  .  .  .  #  .  .  .  .  .  
4 .  #  .  .  .  .  .  .  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .
```
So the check for rotated squares is something like


establish bounds
left bound == x - expansionFactor
lower bound == y+1 (maybe)
can we assume that the expansionFactor and skewFactor always add up to
1+expansionpfactor?

```
  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  .  #  .  .   walk --> x,y --> right4 down0 --> down4 left0 --> left4 up0 
1 .  .  .  .  .  .  .  .  .  .   SKEWFACTOR 0
2 .  .  .  .  .  .  .  .  .  .  
3 .  .  .  .  .  .  .  .  .  .  
4 .  .  .  #  .  .  .  #  .  .  
5 .  .  .  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .


  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  .  .  .  .   walk --> x,y --> right4 down1 --> down4 left1 --> left4 up1 
1 .  .  .  .  .  .  .  #  .  .   SKEWFACTOR 1
2 .  .  .  .  .  .  .  .  .  .  
3 .  .  .  .  .  .  .  .  .  .  
4 .  .  #  .  .  .  .  .  .  .  
5 .  .  .  .  .  .  #  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .

  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  .  .  .  .   walk --> x,y --> right3 down2 --> down3 left2 --> left3 up2 
1 .  .  .  .  .  .  .  .  .  .   SKEWFACTOR 2
2 .  .  .  .  .  .  #  .  .  .  
3 .  #  .  .  .  .  .  .  .  .  
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  .  .  #  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .

  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  .  .  .  .   walk --> x,y --> right2 down3 --> down2 left3 --> left2 up3 
1 .  .  .  .  .  .  .  .  .  .   SKEWFACTOR 2
2 #  .  .  .  .  .  .  .  .  .  
3 .  .  .  .  .  #  .  .  .  .  
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  #  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .

  0  1  2  3  4  5  6  7  8  9
0 .  .  .  #  .  .  .  .  .  .   walk --> x,y --> right2 down3 --> down2 left3 --> left2 up3 
1 .  .  .  .  .  .  .  .  .  .   SKEWFACTOR 2
2 #  .  .  .  .  .  .  .  .  .  
3 .  .  .  .  .  #  .  .  .  .  
4 .  .  .  .  .  .  .  .  .  .  
5 .  .  #  .  .  .  .  .  .  .  
6 .  .  .  .  .  .  .  .  .  .  
7 .  .  .  .  .  .  .  .  .  .  
8 .  .  .  .  .  .  .  .  .  .  
9 .  .  .  .  .  .  .  .  .  .  
A .  .  .  .  .  .  .  .  .  .  
B .  .  .  .  .  .  .  .  .  .
```
```
  0 1 2 3 4
0 . # . . . 
1 . . . . # 
2 . . . . . 
3 # . . . . 
4 . . . # . 

  0 1 2 3 4 
0 . . # . .
1 . . . . .
2 # . . . #
3 . . . . .
4 . . # . .

  0 1 2 3 4 5 6
0 . . . . # . . expansionFactor 5, skewFactor 4
1 . . . . . . .
2 # . . . . . .
3 . . . . . . .
4 . . . . . . #
5 . . . . . . .
6 . . # . . . .
```