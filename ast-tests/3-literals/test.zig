const int_value: i32 = 42;
const float_value: f64 = 3.14;
const bool_value: bool = true;
const string_value = "hello";
var counter: i32 = 0;

pub fn main() void {
    counter = counter + int_value;
    _ = float_value;
    _ = bool_value;
    _ = string_value;
}
