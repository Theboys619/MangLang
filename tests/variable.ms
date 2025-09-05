func factorial(c) {
    if (c <= 1) {
        return 1;
    }

    return c * factorial(c - 1);
}

log(factorial(5));