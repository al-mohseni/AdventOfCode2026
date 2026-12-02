#![allow(nonstandard_style)]

use std::fs::{File};
use std::io::{BufRead, BufReader};
use std::fmt::{Display};
use std::path::Path;

#[derive(Clone, Copy, Debug)]
struct SetItem
{
    id: u128,
    count: u128
}

impl Display for SetItem
{
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result
    {
        write!(f, "SetItem {{ {},{} }}", self.id, self.count)
    }
}

impl PartialEq for SetItem
{
    fn eq(&self, other: &Self) -> bool
    {
        self.id == other.id && self.count == other.count
    }
}

impl Eq for SetItem {}

impl PartialOrd for SetItem
{
    fn partial_cmp(&self, other: &Self) -> Option<std::cmp::Ordering>
    {
        self.count.partial_cmp(&other.count)
    }
}

impl Ord for SetItem
{
    fn cmp(&self, other: &Self) -> std::cmp::Ordering
    {
        self.count.cmp(&other.count)
    }
}

struct MostCommonIdSet
{
    items: Vec<SetItem>
}

impl MostCommonIdSet
{

fn new() -> Self
{
    return MostCommonIdSet{ items: Vec::new() };
}

fn insert(&mut self, id: u128) -> ()
{
    for item in self.items.iter_mut()
    {
        if id == item.id
        {
            item.count += 1;
            return
        }
    }

    self.items.push(SetItem { id, count: 1 });
}

fn toVector(&mut self) -> Vec<SetItem>
{
    self.items.clone()
}
}

impl Iterator for MostCommonIdSet
{
type Item = SetItem;

fn next(&mut self) -> Option<Self::Item>
{
    self.items.iter().next().copied()
}
}

fn main()
{
    const INPUT_FILE_PATH: &str = "/home/alireza/Development/Events/AOC/26/DayOne/PuzzleOne/input"
    let input_file = match File::open(Path::new(INPUT_FILE_PATH))
    {
        Ok(file) => file,
        Err(e) =>
        {
            assert!(false, "Cannot open the file: \"{:?}\".", e);
            return
        }
    };

    let mut input_buf = BufReader::new(input_file);

    let solve_result = solve(&mut input_buf);

    if let Ok(result) = solve_result
    {
        println!("Solved {result}.");
    }
    else
    {
        println!("Error in solve function : \"{:?}\"", solve_result);
    } 
}

fn solve(input_buffer: &mut BufReader<File>) -> Result<u128, String>
{
    println!("Solving");
    
    let mut unique_ids = MostCommonIdSet::new();
    let mut count_of_lines :i32 = 0; 

    for (index, element) in input_buffer.lines().into_iter().enumerate()
    {
        count_of_lines += 1;

        if let Ok(line) = element
        {        
            let id: u128 = match line.parse()
            {
                Ok(value) => value,
                Err(e) => return Err(format!("Cannot parse the line {} to int: \"{:?}\"", index, e).to_string())
            };

            unique_ids.insert(id);
        }
        else
        {
            return Err(String::from("Cannot read line"));
        }
    }

    println!("Read {count_of_lines} lines.");

    let mut ans: u128 = 1;
    let mut ids_vector = unique_ids.toVector();
    ids_vector.sort();
    ids_vector.reverse();

    for (index, id) in ids_vector.iter().take(3).enumerate()
    {
        println!("The most common id at {index} is: {id}.");
        ans *= id.id;
    }

    Ok(ans)
}

#[test]
fn testSolve()
{
    const TEST_FILE_PATH: &str  = "/home/alireza/Development/Events/AOC/26/DayOne/PuzzleOne/test"
    const answer: u128 = 186276;

    let test_file = match File::open(Path::new(TEST_FILE_PATH))
    {
        Ok(file) => file,
        Err(e) =>
        {
            assert!(false, "Cannot open the file: \"{:?}\".", e);
            return
        }
    };

    let mut test_buf = BufReader::new(test_file);
    let solve_result = solve(&mut test_buf);

    if let Ok(result) = solve_result
    {
        assert!(result == answer, "Solved wrong: {result}. Should be {answer}");    
    }
    else
    {
        assert!(false, "Error in solve function : \"{:?}\"", solve_result);
    }
}