use std::str::FromStr;

fn solve() -> String {
    // let input = include_str!("../../../inputs/day08.in");
    let input = include_str!("../../../inputs/day08_sample.in");
    let parsed: Vec<_> = input
        .lines()
        .map(|l| {
            let mut iter = l.split(':');
            iter.next();
            iter.next().unwrap().trim()
        })
        .collect();
    let seed = parsed[0];
    let start = parsed[1].parse::<usize>().unwrap();
    let len = parsed[2].parse::<usize>().unwrap();
    // let mut current_index: usize = 0;

    let mut buffer = String::from_str(seed).unwrap();
    let mut n = 1;
    while buffer.len() < start + len {
        let next = &buffer[(n - 1)..(n - 1) + n];
        let next_part: String = next.chars().rev().collect();
        buffer.push_str(&next_part);
        n += 1;
    }
    String::from_str(&buffer[(start - 1)..(start + len - 1)]).unwrap()
}

fn main() {
    println!("{:?}", solve());
}
