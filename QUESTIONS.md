# Object-Oriented Programming Questions (June 2026, End Semester Pratice)

1. **Create a class `Matrix` to do the following:** *[TOPICS: operator overloading, function overloading, getter, setter, vectors]*
    - Create a 2D Matrix object of variable `n`x `m` size. The size is `1x1` by default, otherwise specified by parametric constructor, or copied from copy constructor. (Dynamic Allocation)
    - Deallocate the vectors when the Matrix object is destroyed (Garbage Collection/Memory Management)
    - Attributes:
        - [Private] 2D vector of values
    - Methods & Overloads:
        - Add(Scalar `n`); Add(`Matrix` m) -> Return `void`
        - Overload Operator `+` to do Add(n) & Add(m) -> `void`
        - Multiply(Scalar `n`); Multiply(Matrix `m`) -> `void`
        - Operator `*` to do Multiply(n) & Multiply(m) -> `void`
        - DotProduct(Scalar `n`); DotProduct(Matrix `m`) -> `void`
        - IsSymmetric() -> `bool`
        - [static] IsSymmetric(Matrix `m`) -> `bool`
        - Transpose() -> `void`
        - [static] Transpose(m) -> `Matrix`
        - ZeroAllValues() -> `void`
        - Set(Index `i`, Index `j`) -> `void&`
        - [[nothrow]] Get() -> `const Matrix&`
    - Test

2. **Create `Singleton` class `GameEngine`, that uses `EntityFactory` to call `Player`, `Enemy` and `Weapon` classes' constructors.** *[TOPICS: virtual classes, static methods, friend function, polymorphism, function overriding, templates, pointers]*
    - Class `GameEngine` must not have more than one instance; the `GameEngine` constructor is private to prevent construction from caller.
    - `GameEngine` instance is statically allocated, and a reference to the statically allocated instance is used to call its methods
    - The static method `const GameEngine& Get()` is used to retrieve the object.
    - Classes `Player`, `Enemy` and `Weapon` are unreachable from caller. Their constructors are private.
    - Class `Player` is also singleton class. Attempting to create new instance of player through `EntityFactory` throws an runtime error.
    - Class `Player` has the following:
        - Attributes: [Private] `Vector<T> inventory`, name, hp, mp, weapon
        - Methods: [Public] get/set name(string), get/set hp(int), get/set mp(int), addHp(), addMp(), rollDamage(), isAlive(), equip(T), takeDmg(int)
    - Class `Enemy` has:
        - Attributes: [Private] name, hp, mp, weapon
        - Methods: [Public] get/set name(string), get/set hp(int), get/set mp(int), addHp(), addMp(), rollDamage(), isAlive(), takeDmg(int)
    - Class `Weapon` has:
        - Attributes: [Private] name, attackPower, durability
        - Methods: [Public] rename(), fuse(Weapon), rollDmg()
    - The three classes have common parent class `BaseClass`. The `BaseClass` is purely virtual class.
    - The `EntityFactory` is friend to all the three classes, allowing it to call the constructor. The method `BaseClass* Create(string& typename)` is used to specify what should be created. An object of the corresponding class is created and returned.
