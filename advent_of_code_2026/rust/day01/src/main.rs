use std::collections::HashMap;

fn solve(input: &str) -> (i32, i32) {
    let counts = input.lines().fold(HashMap::new(), |mut counts, num| {
        counts
            .entry(num.parse::<i32>().unwrap())
            .and_modify(|count| *count += 1)
            .or_insert(1);
        counts
    });

    let mut vec: Vec<_> = counts.iter().collect();
    vec.sort_by_key(|k| k.1);

    let part2: i32 = vec.iter().take(3).map(|p| p.0).product();
    let part1: i32 = vec.iter().rev().take(3).map(|p| p.0).product();

    (part1, part2)
}

fn main() {
    let embedded = include_str!("../../../inputs/day01.in");
    let (part1, part2) = solve(embedded);
    println!("{part1}, {part2}");
}
