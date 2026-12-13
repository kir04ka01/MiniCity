// Mini City (Rust, std only). Run: cargo run
use std::io::{self, BufRead, Write};

const MAP: [&str; 9] = [
    "################",
    "#......#.......#",
    "#......#.......#",
    "#..............#",
    "#.####.###.###.#",
    "#..............#",
    "#......#.......#",
    "#......#.......#",
    "################",
];

fn free(x: i32, y: i32) -> bool {
    MAP[y as usize].as_bytes()[x as usize] != b'#'
}

fn main() {
    let mut player = (1i32, 3i32);
    let mut cash: Vec<(i32, i32)> = vec![(4, 1), (11, 2), (8, 3), (3, 5), (12, 6)];
    let mut cops: Vec<(i32, i32)> = Vec::new();
    let (mut score, mut turn) = (0, 0);
    let stdin = io::stdin();

    loop {
        for (y, row) in MAP.iter().enumerate() {
            let line: String = row
                .chars()
                .enumerate()
                .map(|(x, ch)| {
                    let pos = (x as i32, y as i32);
                    if pos == player { '@' }
                    else if cops.contains(&pos) { 'C' }
                    else if cash.contains(&pos) { '$' }
                    else { ch }
                })
                .collect();
            println!("{line}");
        }
        print!("Cash {score}/5, cops {}. Move (w/a/s/d, q quits): ", cops.len());
        io::stdout().flush().unwrap();

        let mut input = String::new();
        if stdin.lock().read_line(&mut input).unwrap() == 0 { break; }
        let (dx, dy) = match input.trim().chars().next() {
            Some('w') => (0, -1),
            Some('s') => (0, 1),
            Some('a') => (-1, 0),
            Some('d') => (1, 0),
            Some('q') => break,
            _ => continue,
        };
        if free(player.0 + dx, player.1 + dy) {
            player = (player.0 + dx, player.1 + dy);
        }
        turn += 1;

        if !cops.contains(&player) {
            if let Some(i) = cash.iter().position(|&c| c == player) {
                cash.remove(i);
                score += 1;
                cops.push((14, 7)); // every pickup calls one more cop
            }
            if score == 5 {
                println!("You got away with all the cash!");
                return;
            }
            if turn % 2 == 0 { // cops move every second turn
                for c in cops.iter_mut() {
                    let sx = (player.0 - c.0).signum();
                    let sy = (player.1 - c.1).signum();
                    let (mut a, mut b) = ((c.0 + sx, c.1), (c.0, c.1 + sy));
                    if (player.1 - c.1).abs() > (player.0 - c.0).abs() {
                        std::mem::swap(&mut a, &mut b);
                    }
                    if a != *c && free(a.0, a.1) { *c = a; }
                    else if b != *c && free(b.0, b.1) { *c = b; }
                }
            }
        }
        if cops.contains(&player) {
            println!("Busted! Cash: {score}");
            return;
        }
    }
}
