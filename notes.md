// calculate
// stuck?
// collect all cells that have options sorted by the count of the options

I am thinking to have such loop that the calculate is not even aware if it
calculates guess or true path.

The I need to have a checkpoint? A memo of board before it diverges into the
guessed state. But I have it. It is an array at some memory segment.

So I just need to create a new board. A board that has one number guessed. And
see how far I can go with the guess. If I get stuck again what should I do with
that board, drill further down or memorize it and continue with a guess on the
same level? 

Theoretically I am closer to the solution. Or to the invalid state. Actually I
can't detect invalid state. I don't even know what it is.

Can I say that invalid state is when some cell has zero options? Let's try.


