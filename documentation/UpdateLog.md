# v0.2

Improvements:
* Game objects throw an error if engine isn't set
* If loading a sound fails, it isn't added to the engine's variables 
* Replaced `std::unordered_map` with `tsl::robin_map` for performance
* Chunk containers use regular pointers instead or `std::shared_ptr`

Fixed bugs:
* Crashes with the creation of objects
* Crashes with empty animations when incrementing frame numbers
* Crashes with sorting items into chunks
* Chunk containers using `std::unique_ptr` which can't be copied

