use std::collections::HashMap;

enum Instruction<'a> {
    At(i32, i32),
    From(&'a str, i32, i32),
    Between(&'a str, &'a str),
}

fn execute(key: &str, handlers: &HashMap<&str, Instruction>) -> (i32, i32) {
    match handlers[key] {
        Instruction::At(x, y) => (x, y),
        Instruction::From(a, x, y) => {
            let a_cd = execute(a, handlers);
            (a_cd.0 + x, a_cd.1 + y)
        }
        Instruction::Between(a, b) => {
            let a_cd = execute(a, handlers);
            let b_cd = execute(b, handlers);
            ((a_cd.0 + b_cd.0) / 2, (a_cd.1 + b_cd.1) / 2)
        }
    }
}

fn solve() -> (i32, i32) {
    let embedded = include_str!("../../../inputs/day07.in");
    // let embedded = include_str!("../../../inputs/day07_sample.in");

    let mut func_map: HashMap<&str, Instruction> = HashMap::new();

    embedded.lines().for_each(|l| {
        let words: Vec<&str> = l.split_whitespace().collect();
        match words.len() {
            4 => {
                let key = words[0];
                let mut coordinates = words[3].split(',');
                let x = coordinates.next().unwrap().parse::<i32>().unwrap();
                let y = coordinates.next().unwrap().parse::<i32>().unwrap();
                func_map.insert(key, Instruction::At(x, y));
            }
            5 => {
                let key = words[0];
                let rel_key = words[4];
                let mut coordinates = words[2].split(',');
                let x = coordinates.next().unwrap().parse::<i32>().unwrap();
                let y = coordinates.next().unwrap().parse::<i32>().unwrap();
                func_map.insert(key, Instruction::From(rel_key, x, y));
            }
            6 => {
                let key = words[0];
                let rel_key_1 = words[3];
                let rel_key_2 = words[5];
                func_map.insert(key, Instruction::Between(rel_key_1, rel_key_2));
            }
            _ => panic!("ill-formed input"),
        }
    });
    execute("SHOVEL", &func_map)
}

fn main() {
    println!("{:?}", solve());
}
