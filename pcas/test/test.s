; by convention, this file shouldn't be preprocessed, only assembled \
			but that's not particularly important right now. this is still a comment!

%define YOU_SHOULD_SEE_THIS \
		SIMPLY_CONCAT
%line 357 file.c
and to check, we still have new lines right?

; takes as a list i.e. example 1,2,3,4,5,6,7...
%macro example 4
	mov eax,%1
	mov eax,%2
	mov eax,%3
	mov eax,%4
%endmacro

%imacro another 2
	example %1, %2, 3, 4
#endmacro
