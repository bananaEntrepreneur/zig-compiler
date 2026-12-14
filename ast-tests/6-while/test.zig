pub fn main() void {
    var index: i32 = 0;
    var result: i32 = 0;

    while (index < 5) {
        index = index + 1;
    }

    while (index < 10) : (index = index + 1) {
        result = result + index;
    }

    while (index > 0) : (calculate(index)) {
        index = index - 1;
    }

    _ = result;
}