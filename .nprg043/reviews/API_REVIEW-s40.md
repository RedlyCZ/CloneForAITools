# DISCLAIMER 
Generative AI was used to deepen my understanding / correct me on some parts of the design.
It also helped me in implementing the numactl in a small way (error handling, other menial tasks)


## First Impression

There is a README and an example program. The README says what the library does and
lists the classes. It doesn't say how to link against it — no mention of a cmake target,
nothing about whether you copy the headers manually. I had to read the CMakeLists to
figure that out. There's also nothing about what happens on bad input, throws or return
codes, I had to guess from the signatures. Bigger problem: the project doesn't compile.
The signature of `validate()` in the header doesn't match the definition in the cpp:
```cpp
//cli_parser.hpp
bool validate(const std::vector<std::string>& args);
//cli_parser.cpp
bool CLIParser::validate() { return true; };
```

## High-Level API Design

`CLIParser` is for setup, `CLIRequester` is for reading results after parsing. That
separation makes sense — you can't accidentally read results from the parser or
reconfigure it after parsing. `CLIParser` is mutable during setup, `CLIRequester` is
read-only. The chaining on `Option<T>` like `.set_argc(1).mandatory().set_help_message(...)`
reads cleanly and keeps each option's configuration in one place.

`Option<int>` has `set_min_value` and `set_max_value`, `Option<std::string>` has
`set_enum_values`, and since it's a template you could in theory specialise `Option<T>`
for a custom type. Whether that actually works is unclear — `validate()` on
`AbstractOption` takes a raw `std::string`, so the custom type would have to deserialise
itself from a string inside `validate()`. That's a reasonable approach but it's not
written down anywhere.

Error handling is undocumented. The constructor takes an `ostream&` which is probably
for error output, but the Doxygen never says when or what gets written there, or whether
the library writes anything at all vs expecting the caller to handle output itself.
`validate()` returns bool but there's nothing saying whether `parse()` is safe to call
after `validate()` returns false, or what state `CLIRequester` would be in if you did.
I added a guard but I shouldn't have to guess at either of those things.

## Writing numactl

Flags were straightforward:

```cpp
parser.add_flag("--hardware").set_help_message("Print hardware configuration.");
parser.add_alias("-H", "--hardware");
parser.add_flag("--show").set_help_message("Show current NUMA policy.");
parser.add_alias("-s", "--show");
```

Aliases work as expected. Passing a help string to `set_help_message` and having
`get_help()` print it automatically is useful and saves writing the full usage text by
hand every time.

`numactl` requires that `-m`, `-i` and `-p` are mutually exclusive. The library has no
way to express this so I retrieved all three values after parsing and checked manually
that at most one was set. This check belongs in the parser, not the application — you
should be able to declare at registration time that only one of a group of options can
be present, and have `validate()` catch violations automatically.

`numactl` also needs at least one positional argument (the command to run). The library
has `get_plain_arg(int index)` but nothing to mark a positional arg as required, so I
wrapped the call in a try-catch. If the user forgets the command, `validate()` won't
catch it.

Options `-m`, `-i` and `-C` take values like `"0,2,4-7,all"`. The library gives back a
raw string and leaves all the parsing to you. That's a reasonable scope decision but it
should be mentioned in the docs so users don't go looking for a built-in range parser
that doesn't exist.

## Detailed Comments

`get_option_values<T>()` always returns a vector even when `set_argc(1)` means there
will only ever be one value. Every call site ends up writing `.front()`. A
`get_option_value<T>()` that returns a single value would be less annoying. Also,
`CLIRequester` stores values as `unique_ptr<AbstractOptionValue>` and retrieval requires
the right template type — if you pass the wrong type it's not documented what happens,
throw, UB, or empty vector.

`parse()` called without `validate()` first has no documented behaviour. An `ostream&`
stored as a member will dangle if the stream is destroyed before the parser. 
`get_plain_arg(int index)` doesn't say what happens on out-of-range index. All three
need a note in the Doxygen.

`remove_option()` is broken by design. The alias table only maps alias to basename, not
the other way around. Removing an option leaves all its aliases in the table pointing
at a name that no longer exists. `remove_option()` needs to scan the alias table and
remove every entry that points at the basename being removed.

`CLIParser` and `CLIRequester` have Doxygen, `AbstractOption` and `OptionBuilder` have
none. Users write code against the `OptionBuilder` chain so at minimum those methods
need docs explaining what each one does and what happens if you pass invalid arguments
to them. One naming issue: `set_plain_arg_delimeter` is misspelled, it should be
`delimiter`. Fixing a typo in a public method name is a breaking change once anyone has
written code against it, so it's better to catch it now.

`get_help()` is manual. Either call it automatically when `argc` is zero or document
clearly that the caller has to do it — right now neither is done and it's easy to
forget.

## Summary

The `CLIParser`/`CLIRequester` split is good, keep it. Before anything else, fix the
`validate()` signature mismatch — the project won't build with it. `remove_option()`
needs a reverse alias lookup or it will leave dangling entries. Document what happens
when `parse()` is called without `validate()`, when `get_plain_arg()` gets an
out-of-range index, and what the lifetime requirement is on the `ostream&`. Add Doxygen
to `AbstractOption` and `OptionBuilder`. On the design side, mutually exclusive options
and mandatory positional arguments both need to be declarable on the parser, not checked
manually in application code after the fact.
