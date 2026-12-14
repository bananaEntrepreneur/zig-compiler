pub fn main() void {
    for (items) |item| {
        process(item);
    }

    for (getStart()..getEnd()) |element| {
        const result = calculate(element);
        process(result);
    }
}