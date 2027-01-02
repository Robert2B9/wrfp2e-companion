# C++ notes for readers who know Java or C#

Grows with the questions asked in reviews. Each answer is about code in this repo.

## Finding your way

**Where is the window?** In `src/ui/Main.qml`. The `.qml` files *are* the screens: they say what is drawn and where, much like XAML in C#. The `.cpp` and `.hpp` files beside them are the controllers.

**Why two files for one class?** The `.hpp` file (header) says what a class has. The `.cpp` file says how it works. Other files only read the header. So read the `.hpp` first, as you would read an interface.

## Syntax

**`Profile::current(...)` in a `.cpp` file.** Not a constructor. `::` means "belongs to": this is the method `current` of the class `Profile`. In Java and C# a method stands inside its class, so there is no need to say whose it is. Here the body is in another file, so there is.

A constructor is when the name comes twice, as in `CareerPath::CareerPath(Career first)`: the method `CareerPath` of the class `CareerPath`.

`::` is also used for namespaces, where C# and Java use a dot: `std::vector` is `vector` in the namespace `std`.

**`[[nodiscard]]`.** An *attribute*, a note to the compiler. The same idea as `@Override` in Java or `[Obsolete]` in C#, with double square brackets. This one means "warn if somebody calls this and ignores the answer". Calling `profile.current(...)` without using the result is always a mistake, and now the compiler says so.

**`const` after a method.** The method promises not to change the object.

**`const Profile &profile`.** `&` means the original and not a copy; `const` means it won't be changed. Without `&`, C++ copies the whole object.

**`std::move(x)`.** Hands over the contents of `x` instead of copying them. Don't use `x` afterwards.

**`template <typename T>`.** Generics: `PerCharacteristic<int>` works like `List<int>` in C#.
