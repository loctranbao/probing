use std::collections::{HashMap, HashSet, VecDeque};

fn distance(a: i32, b: i32, g: &HashMap<i32, Vec<i32>>, c: &mut HashMap<(i32, i32), i32>) -> i32 {
    if c.contains_key(&(a, b)) {
        c[&(a, b)]
    } else {
        let mut d = 0;
        let mut q = VecDeque::new();
        let mut visited = HashSet::new();
        q.push_back(a);
        visited.insert(a);
        loop {
            let mut level = VecDeque::new();
            loop {
                match q.pop_front() {
                    Some(v) => {
                        if v == b {
                            c.insert((a, b), d);
                            c.insert((b, a), d);
                            return d;
                        } else {
                            for e in &g[&v] {
                                if !visited.contains(e) {
                                    visited.insert(*e);
                                    level.push_back(*e);
                                }
                            }
                        }
                    }
                    None => {
                        break;
                    }
                }
            }
            q = level;
            d += 1;
        }
    }
}

fn solve(input: &str) -> (i32, i32) {
    let graph: HashMap<i32, Vec<i32>> = input.lines().fold(HashMap::new(), |mut acc, line| {
        let vec: Vec<&str> = line.split('-').collect();
        let vertice = vec[0].parse::<i32>().unwrap();
        let edges: Vec<i32> = vec[1]
            .split(',')
            .map(|s| s.parse::<i32>().unwrap())
            .collect();
        for e in edges {
            acc.entry(vertice)
                .and_modify(|g| g.push(e))
                .or_insert(vec![e]);
            acc.entry(e)
                .and_modify(|g| g.push(vertice))
                .or_insert(vec![vertice]);
        }
        acc
    });

    // find 4 corner vertices
    let mut corners =
        graph
            .iter()
            .fold(Vec::new(), |mut acc: Vec<i32>, item: (&i32, &Vec<i32>)| {
                if item.1.len() == 2 {
                    acc.push(*item.0);
                }
                acc
            });
    corners.sort();

    let mut cache: HashMap<(i32, i32), i32> = HashMap::new();
    let mut part1 = 0;

    for v in graph.keys() {
        let d1 = distance(*v, corners[0], &graph, &mut cache);
        let d2 = distance(*v, corners[1], &graph, &mut cache);
        let d3 = distance(*v, corners[2], &graph, &mut cache);
        let d4 = distance(*v, corners[3], &graph, &mut cache);
        if d1 == d2 && d1 == d3 && d1 == d4 {
            part1 = *v;
        }
    }

    let cordinates = vec![(0, 0), (47, 30), (29, 59), (56, 35)];
    let mut points = vec![];
    for i in 1..4 {
        // let d = distance(i, 7, &graph, &mut cache);
        let d = distance(i, 2026, &graph, &mut cache);
        let mut p = HashSet::new();
        for j in 0..d {
            let x = cordinates[i as usize].0 + j;
            let y = cordinates[i as usize].1 + (d - j);
            p.insert((x, y));

            let x = cordinates[i as usize].0 - j;
            let y = cordinates[i as usize].1 + (d - j);
            p.insert((x, y));

            let x = cordinates[i as usize].0 + j;
            let y = cordinates[i as usize].1 - (d - j);
            p.insert((x, y));

            let x = cordinates[i as usize].0 - j;
            let y = cordinates[i as usize].1 - (d - j);
            p.insert((x, y));
        }
        points.push(p);
    }

    let common_ref: Vec<_> = points[0]
        .iter()
        .filter(|x| points[1].contains(x) && points[2].contains(x))
        .collect();

    println!("{:?}", common_ref);

    // println!("{}", distance(corners[0], corners[3], &graph, &mut cache));
    // println!("{}", distance(corners[1], corners[2], &graph, &mut cache));
    // println!("{}", distance(corners[1], corners[3], &graph, &mut cache));
    // println!("{}", distance(corners[2], corners[3], &graph, &mut cache));
    // println!("{}", cache[&(corners[1], corners[2])]);
    // println!("{}", cache[&(corners[2], corners[3])]);
    // println!("{}", cache[&(corners[3], corners[0])]);

    // println!("{}", distance(1, 2, &graph, &mut cache));
    // println!("{}", distance(2, 3, &graph, &mut cache));
    // println!("{}", distance(1, 3, &graph, &mut cache));
    // The light with ID 1 goes at coordinates 47,30.
    // The light with ID 2 goes at coordinates 29,59.
    // The light with ID 3 goes at coordinates 56,35.

    println!("{:?}", corners);
    println!("{:?}", cache.len());

    (part1, 0)

    // todo!()
}

fn main() {
    // let embedded = include_str!("../../../inputs/day06_sample.in");
    let embedded = include_str!("../../../inputs/day06.in");
    let (part1, part2) = solve(embedded);
    println!("{part1}, {part2}");
}
