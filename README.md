# ENGLISH IS BISECTION
Copyright (C) 1976.12.27 TOP WAYE topwaye@hotmail.com

Basic human brain language logic shown by a recursive algorithm running on a basic CPU architecture

**Give some words to Bisection:**

>play what  
at home  
bad  
playing cards  

**Bisection gives you sentences:**

>what don't you play at home  
what don't you at home play  
would you have been playing cards at home  
what do you think you play at home  
you aren't at home  
not bad  
don't (you) be bad  
my love shan't in my verse ever live young  
are you singing or are you dancing  
who is he  
who is bad  
who do you want to be  
who do you want to love  
who do you want to play with  
with who do you want to play  
do you want not to be loved  
what do you give him  
who do you give money to  
are you who you are  
does he love everything for him that you do  
does he love everything that you do for him  
does he love that you do everything for him  
does he love what you do for him  
where to go  
where do you go  
where are you  
where do you play cards  
aren't you as tall as him  
aren't you as tall as he is (tall)  
don't you work as hard as you can (work) (hard)  

Bisection shows how our brains actually think to form sentences
<img width="600" height="600" alt="English" src="https://github.com/user-attachments/assets/2049e27c-6f18-4965-91e2-89d82c0c5b19" />
<img width="600" height="600" alt="English" src="https://github.com/user-attachments/assets/94249871-59f7-42d6-ab99-0585c8c1a724" />
<img width="600" height="600" alt="English" src="https://github.com/user-attachments/assets/e87903c2-a456-4962-b30f-81799847b333" />

All the thinking in our brains is just mathematical permutations and combinations

## GUI

Launch `bisection.exe` without arguments to open the sentence-structure explorer. Select a group and sentence to see its generated text and a custom-drawn graph of the linked words and sentence containers. Blue lines show next/previous word links, orange lines show segment/down links (word down-links are laid out horizontally), green lines show nested-sentence links, and purple lines show sentence-start links. Scroll over the sentence list or graph to navigate; the sentence list's vertical scrollbar can also be dragged or clicked. Hold Shift while scrolling over the graph to move horizontally. Custom-styled horizontal and vertical scrollbars appear when the graph exceeds its viewport; drag a scrollbar thumb or click its track to navigate. Left/right arrow keys switch groups, up/down arrows select sentences, Page Up/Page Down move by ten sentences, and Home/End select the first/last sentence. Shift+left/right scrolls the graph horizontally. The interface draws its own sentence list, graph, and scrollbars rather than using Windows list or tree controls. As a result, these controls do not currently expose native list/tree semantics to screen readers or support Tab-based control navigation. The viewer also has fixed display limits (96 sentences per group, 128 graph nodes, 256 graph links, and 512 bytes of sentence text); omitted or truncated content is indicated in the UI.

Passing a group number (0-4) runs the original console output for that group, for example `bisection.exe 0`.
