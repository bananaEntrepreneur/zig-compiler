pub fn main() void {
    const value: i32 = 10;
    var result: i32 = 0;

    if (value > 0)
        result = 1;

    if (value > 5) {
        result = 2;
    } else {
        result = 3;
    }

    if (value > 0)
        calculate(value)
    else
        result = 6;

    _ = result;
}