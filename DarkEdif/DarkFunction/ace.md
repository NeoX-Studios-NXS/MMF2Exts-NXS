**Conditions:**
1. On Error (Immediate)
True whenever the extension encounters an error.

2. On Function (Immediate)
True whenever a function of the provided name is executed.

**Actions:**
1. Parameters

    1. Add integer parameter
    Adds an integer parameter.

    2. Add float parameter
    Adds a float parameter.

    3. Add string parameter
    Adds a string parameter.

    4. Add boolean parameter
    Adds a boolean parameter.

    5. Remove parameter
    Removes a parameter.

2. Function

    1. Call function
    Calls a function by name.

    2. Call function with delay
    Calls a function by name with delay (Milliseconds or event loops).

3. Returns (Only valid if function is set to a specific return type)

    1. Return integer
    Returns an integer.

    2. Return float
    Returns a float.

    3. Return string
    Returns a string.

    4. Return boolean
    Returns a boolean.

**Expressions:**
1. Error message
Returns the latest error message.

2. Parameters

    1. Integer parameter
    Retrieves an integer parameter.

    2. Float parameter
    Retrieves a float parameter.

    3. String parameter
    Retrieves a string parameter.

    4. Boolean parameter
    Retrieves a boolean parameter (0 or 1).

    5. Set integer parameter
    Sets the value of an integer parameter. Returns 0.

    6. Set float parameter
    Sets the value of a float parameter. Returns 0.0.

    7. Set string parameter
    Sets the value of a string parameter. Returns "".

    8. Set boolean parameter
    Sets the value of a boolean parameter. Returns 0.

    9. Number of parameters
    Retrieves the total number of parameters.

    10. Number of parameters by type
    Retrieves the number of parameters by type.

3. Function

    1. Call function
    Calls a function by name. Returns 0.

    2. Call function, return integer
    Calls a function by name. Returns integer value if set.

    3. Call function, return float
    Calls a function by name. Returns float value if set.

    4. Call function, return string
    Calls a function by name. Returns string value if set.

    5. Call function, return boolean
    Calls a function by name. Returns boolean value if set.

    6. Loop index
    Retrieves the loop index of the current function if it was set to loop.

    7. Current function name
    Retrieves the name of the current function.

4. Returns

    1. Integer return
    Retrieves latest integer return value.

    2. Float return
    Retrieves latest float return value.

    3. String return
    Retrieves latest string return value.

    4. Boolean return
    Retrieves latest boolean return value (0 or 1).