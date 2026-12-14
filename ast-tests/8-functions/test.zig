fn add(a: i32, b: i32) i32 {
    return a + b;
}

pub fn main() void {
    const result: i32 = add(10, 20);
    _ = result;
}
