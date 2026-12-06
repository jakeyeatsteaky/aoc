
# Day 4 - Repair the shipping container barcodes

Input: a list of all the barcodes

Barcodes consist of an ordered list of any six colors: ROYGBV

'?' means it can't be determined 
Example:
```
rgbrgbrgbr --> 3 (rgb)
?rv        --> 2 (vr)
o??v???y   --> 5 (ovyvo)
??bg?v??   --> 4 (bvbg)
??b?????   --> 1 (bbbbbbbb)
???        --> 1 (rrr)
```

The barcode printer charges per-instruction. 

Output: sum of the shortest sequence of instructions possible for each barcode

`?` are dont-cares so for `?rv` 

you could do `xrv` but it'd be even cheaper to produce the instruction `vr` which would 

truncate where necessary

individually we can read each string into virtual memory
then we have an array of strings we can analyze
this analyze step needs to:
- identify some pattern
- check a substring's validity
- return length

For checking the substrings validity, we need to perform some minimize operation.  so we can start with either the 
largest substring possible i.e. the exact barcode, then reduce from there.  OR we can start with an individual character,
and once it fails to be applicable to the barcode, we append something.  But what do you append? also how do the ? factor in?

#### Start big and reduce approach
lets look at the first example
`rgbrgbrgbr`
as it stands we can check the string `rgbrgbrgbr` with an output of 10
since that worked, we decrement from the key and check: 

Maybe instead of starting with the substring which IS the entire string, start with the 
leftmost KNOWN CHARACTER. 

this might make the olgorithm applicable to both sequences w/ and w/o ?

```
Iteration: r g b r g b r g b r     Output  

0          r g b r g b r g b r     10
1          r g b r g b r g b|r      9  
2          r g b r g b r g|r        X
3          r g b r g b r|r          X
4          r g b r g b|r g b r      6   
5          r g b r g|r              X
6          r g b r|r                X 
7          r g b|r g b r g b r      3 
8          r g|r                    X 
9          r|r                      X
```
So for this way, we have to iterate to the smallest no matter what in case theres one that works thats shorter
I think if we start with the shortest, then we can just return the first applicable

#### Start big algorithm with (?)
We have the reference string against which we are checking our possible substring
A possible substring starts as == reference string


bvbg
```
Iteration: ? ? b g ? v ? ?     possible Output    
0          ? ? b g ? v ? ?     checkPossible(??bg?v??) --> 
1          
```
               |
? ? b g ? v ? ?|? ? b g ? v ? ?      ? ? b g ? v|? ? b g v
      ^     ^        ^                                    ^ 

o ? ? v ? ? ? y|o ? ? v ? ? ? y 

get criteria -- known characters
must contain all known characters and any ? between
shortest substring whic ^

r,g,b

r g b r g b r g b r
  ^ 
      ^

      r ? ? ? ? r v

      ? y ? b|? y ? b 
      byb


? r o ? v v v|? r o ? v v v 
  ^         ^



from full string to single character
    known = getAllPossibleKnownSubstrings(string) // what are the ??
    possiblemin = compareSubstring(known) //



##### checkPossible(??bg?v??)
```
Iteration: ? ? b g ? v ? ?     possible Output    
0          ? ? b g ? v ? ?        
               ^     ^          4 unique values
```



Is it possible to make some assumption about a possible size?  
i.e. we go 

0 1 2 3 4 5 6 7
? ? b g ? v ? ?
^             ^  if str[p1] == str[p2] then we can say the possible size == p2-p1 == 7
                 both pointers refer to the start of a sequence

Maybe, so lets try with known values.  I think the difference between a thing with and without ? 
is that for each character we need to try all the possible characters. Who cares about intractability? `:,)`

#### Maybe this pointer checker and "possible min size" algorithm (DISREGARD THIS ONE)
Okay so for this we can assume at that "max" possible size is just the size of the string itself which means 
for our comparison purposes, we need to extend the string once:
0 1 2 3 4 5 6 7 8 9   A B C D E F
r g b r g b r g b r | r g b r g b r g b r
^                     ^                     minsofar possible --> CheckIfItWorks() --> A - 0 == 10
^                 ^                         minsofar possible --> CheckIfItWorks() --> 9 - 0 == 9

So at each of those points above we have to do the following:

Iteration 1
0 1 2 3 4 5 6 7 8 9   A B C D E F
r g b r g b r g b r | r g b r g b r g b r
^                     ^                     iterate from p1 -> p2, if they don't match, then get rid of this option
                  ^                     ^   if they work we return the possible size:

Iteration 2
0 1 2 3 4 5 6 7 8     A B C D E F
r g b r g b r g b     r g b r g b r g b r
^                     ^                   
                ^                     ^                 



#### Start small, and increase til one works
```
Iteration: r g b r g b r g b r     Output    
0          r|r                      X
1          r g|r                    X 
2          r g b|r g b r g b r      3 --> return
```
This would hypothetically be more efficient, but for the purposes of this, does it really matter?
I think we can proceed with this approach, but I wonder if something about the thoroughness of  the 
other method will be better somehow. How about these ? parts

#### Start Small algorithm with (?)
```
Iteration: ? ? b g ? v ? ?     Output    
0          
```