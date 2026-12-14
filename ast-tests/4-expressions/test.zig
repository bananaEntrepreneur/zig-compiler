pub fn main() void {
    const a: i32 = 10;
    const b: i32 = 3;
    var result: i32 = a + b * 2;

    result = result - 4;

    const user = getUser();

    const account = user.getAccount();

    user.setName("Alex");

    const formatted = user.formatName("Mr.");
    const total = calculate(result, balance);

    printResult(total);

    _ = user.name;
    _ = user.age;
    _ = user.address.city;
    _ = formatted;
}