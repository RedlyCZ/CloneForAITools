# Review

This review is trying to be as objective as it can be. 
I decided to split this into sections, so the text wouldn't 
be in one single paragraph.

## First impression

When I first looked on the Readme of the library I thought about 
how small it is and how many public methods it has. And by 
that I mean how cool that the authors were able to make such a library 
in such a compact way. Then I started to read the Readme and I found that 
it was quite small and the biggest part of it were 2 examples. 
The first impression was quite good.

## Building

When I cloned the project I found out that it doesn't compile... 
The problem was in the source file, I suppose that someone forgot 
to change the signature of a function:

`bool CLIParser::validate() { return true; };`

to

`bool CLIParser::validate(const std::vector<std::string>& args) { return true; };`

It wasn't complicated to fix this up, but I needed to read the
build output in C++ and that was quite unnecessary in my opinion.

## Doxyfile and comments

In the source file I came across the Doxyfile in `docs` and I decided 
to try out the Web format of the documentation the Doxygen provides. 
And I didn't find the a tutorial in Readme how to do it. Obviously 
I don't blame the authors for that but It would be good to write 
at least 10 words that I need to jump in that directory and use 
doxygen there.

And when I did that (even though I agree that reading comment in 
the source code is better) I didn't find a description of the class 
`Option`, `OptionBuilder` etc. I looked in the source files and 
to my surprise these classes and methods weren't commented although 
other classes like `CLIRequester` and `CLIParser` were. This will 
strike me later when I would try to make the `numactl` program.

## Example program

In the example program I tried to find every possible usage of 
the library. But I couldn't. The biggest problem with the example 
program was that code defines options but never uses them. Moreover,
the example program doesn't use every method such as `mandatory()` or 
`set_min_value()`. But It doesn't mean that authors didn't show 
me how to do that. They did, but in the Readme. I would understand 
if they copied example program's code into the Readme, but they 
didn't. And a small detail: `.hpp` files are completely useless in the
example program. 

## Numactl

I decided to show some problems with the design in this section because 
I can explain on an example why I think it would be better to change some 
things.

### Adding project

Firstly I needed to find out how to add a project to this structure.
When I looked into the Readme I found this:
```readme
## Sestavení
Je zcela obstaráno přiloženým CMake a skripty.
```
then I needed to look in every CMakeLists.txt and some of them I 
needed to change and one to add. Why it isn't in the Readme, I don't 
know.

### Initializing options

First funny thing I found in the Doxyfile, why there is a method 
`remove_alias/option/flag()` ? I can't complain because this particular 
thing doesn't constrain me.

I didn't find the way to change the delimiter. It doesn't mean that 
I wanted to but I think it was necessary. (Moreover I don't know what  
is the default delimiter).

The biggest thing that worries me is that I needed to repeat the name 
of the option, because the method `add_alias(...)` belongs to the parser
and not to the option itself. Second thing is that I don't know if the 
library supports same names with different types. I suppose so, because 
templates were used, but the Readme tells me nothing.

The second biggest problem was with the integer type and string type. 
I would appreciate maybe some lambda (or functor) that would validate 
an input. But no, I have only something like `set_min_value()` and max 
value. String type doesn't have any regex for example. For `numactl` 
I needed to use enum types for integers and unfortunately it doesn't 
support comma separated values.

### Using the options

Third big problem was getting arguments. The library provides the method 
`get_plain_arg(int)` but there is no vector of these arguments. Even 
though the library has private `std::vector<std::string> plain_args_`.
And there is no public getter of that value. And because of that I 
needed to write this not so good looking code:

```cpp
auto&& program_to_run = req.get_plain_arg(0); 

std::vector<std::string> arguments;
int i = 1;
while (true) {
    try {
        auto&& plain_arg = req.get_plain_arg(i);
        if (plain_arg.empty()) {
            break;
        }
        arguments.push_back(plain_arg);
    } catch (...) {
        break;
    }
    ++i;
}
```

because:

1. I don't know if the program to run is the first argument
2. I don't know if `get_plain_arg(99999999999)` will return an empty vector or an exception
    - again no documentation for that

Unfortunately this could be easily avoided. 

Firstly, getting options/flags has a strange name, when I use `get_flag()` 
I expect getting that instance of the class but definitely not the bool. 
And secondly I needed to remember the name of the option, in this case 
it wasn't so hard but if I wanted to create a CLI tool like Git with 
that library it would be problematic (if not impossible).

## Some details

When I was using this library I wanted to create some basic version 
of `numactl` with a small amount of options, I didn't want to somehow 
find every possible way to break the library nor intentionally find 
some mistakes. I understand that having methods that define options 
that mutually excludes is hard to think of. There are some problems 
that weren't mentioned earlier but should be in this review. Some of 
them are obvious but weren't mentioned in Readme:

- What if I create multiple options with the same name.
- What if I create an option with an empty name ?
- What if I set some values like min in int type to -1 and max to -5 ?
- What if 2 options would have the same name (or aliases) ?
- What if I call `parse()` too many times ?
    - and between the calls I would add options (or delete for example)
- What would be the result of some methods like `get_flag(...)`, exception or bool ?

and so on.

By this I want to say that documentation (or comments in the code) 
should answer these questions. This Readme doesn't.

## Conclusion

This library has many problems with documentation, absence of some 
useful methods and sometimes ambiguous naming of methods. 
But I don't want to speak only in bad way. I found that authors 
use templates for options which isn't quite easy to write, 
they are using some advanced C++ like `make_unique()` 
and `std::move()` functions. I can see that they know how 
to write good and fast code in C++. Only design is ill-conceived.
I hope that this review will help to fix this. For that I will 
make some list of things that should be change ASAP:

- rename `get_option/flag()` methods
- make these functions to take variables that contain some option and not a string
- move the method `add_alias()` to the option
- add support for lambda in options
- add changing delimiter
- copy the code from Readme to example program (and add every method's usage there)
- make the code compile when someone downloads it
- add to the Readme:
    - tutorial how to generate with Doxy
    - tutorial how to create some CMakeLists.txt to add a new project (or how to use this library elsewhere)
    - explain some edgecases
    - expand it

Please remember that this particular review means nothing to 
the grading and I really want to help you.