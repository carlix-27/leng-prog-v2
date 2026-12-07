//! Soluciones de referencia del tema 08.

use std::cell::RefCell;
use std::rc::Rc;

#[derive(Debug, PartialEq)]
pub enum List {
    Cons(i32, Box<List>),
    Nil,
}

pub fn cons(value: i32, tail: List) -> List {
    List::Cons(value, Box::new(tail))
}

pub fn sum(list: &List) -> i32 {
    match list {
        List::Cons(v, tail) => v + sum(tail), // `tail: &Box<List>` se desreferencia solo
        List::Nil => 0,
    }
}

pub fn len(list: &List) -> usize {
    match list {
        List::Cons(_, tail) => 1 + len(tail),
        List::Nil => 0,
    }
}

pub fn to_vec(list: &List) -> Vec<i32> {
    let mut out = Vec::new();
    let mut current = list;
    while let List::Cons(v, tail) = current {
        out.push(*v);
        current = tail;
    }
    out
}

pub fn from_slice(values: &[i32]) -> List {
    let mut list = List::Nil;
    for &v in values.iter().rev() {
        list = cons(v, list);
    }
    list
}

#[derive(Debug, PartialEq)]
pub enum Tree {
    Leaf,
    Node(Box<Tree>, i32, Box<Tree>),
}

impl Tree {
    pub fn new() -> Tree {
        Tree::Leaf
    }

    pub fn insert(&mut self, value: i32) {
        match self {
            Tree::Leaf => *self = Tree::Node(Box::new(Tree::Leaf), value, Box::new(Tree::Leaf)),
            Tree::Node(left, v, right) => {
                if value < *v {
                    left.insert(value);
                } else if value > *v {
                    right.insert(value);
                }
            }
        }
    }

    pub fn contains(&self, value: i32) -> bool {
        match self {
            Tree::Leaf => false,
            Tree::Node(left, v, right) => {
                if value == *v {
                    true
                } else if value < *v {
                    left.contains(value)
                } else {
                    right.contains(value)
                }
            }
        }
    }

    pub fn in_order(&self) -> Vec<i32> {
        match self {
            Tree::Leaf => Vec::new(),
            Tree::Node(left, v, right) => {
                let mut out = left.in_order();
                out.push(*v);
                out.extend(right.in_order());
                out
            }
        }
    }

    pub fn height(&self) -> usize {
        match self {
            Tree::Leaf => 0,
            Tree::Node(left, _, right) => 1 + left.height().max(right.height()),
        }
    }
}

impl Default for Tree {
    fn default() -> Self {
        Tree::new()
    }
}

pub fn tree_from(values: &[i32]) -> Tree {
    let mut tree = Tree::new();
    for &v in values {
        tree.insert(v);
    }
    tree
}

#[derive(Debug)]
pub enum RcList {
    Cons(i32, Rc<RcList>),
    Nil,
}

pub fn rc_cons(value: i32, tail: &Rc<RcList>) -> Rc<RcList> {
    Rc::new(RcList::Cons(value, Rc::clone(tail)))
}

pub fn rc_to_vec(list: &RcList) -> Vec<i32> {
    let mut out = Vec::new();
    let mut current = list;
    while let RcList::Cons(v, tail) = current {
        out.push(*v);
        current = tail;
    }
    out
}

pub fn shared_lists() -> (Rc<RcList>, Rc<RcList>, Rc<RcList>) {
    let nil = Rc::new(RcList::Nil);
    let a = rc_cons(5, &rc_cons(10, &nil));
    let b = rc_cons(3, &a);
    let c = rc_cons(4, &a);
    (a, b, c) // a tiene 3 dueños: la variable `a`, la cola de b y la cola de c
}

#[derive(Debug)]
pub struct Person {
    pub name: String,
}

#[derive(Debug)]
pub struct Account {
    pub number: u32,
    pub owner: Rc<Person>,
}

pub fn open_accounts(owner: &Rc<Person>, numbers: &[u32]) -> Vec<Account> {
    numbers
        .iter()
        .map(|&number| Account { number, owner: Rc::clone(owner) })
        .collect()
}

#[derive(Debug, Default)]
pub struct HitCounter {
    hits: RefCell<u32>,
}

impl HitCounter {
    pub fn new() -> HitCounter {
        HitCounter { hits: RefCell::new(0) }
    }
    pub fn hit(&self) {
        *self.hits.borrow_mut() += 1;
    }
    pub fn hits(&self) -> u32 {
        *self.hits.borrow()
    }
}

pub fn mut_borrow_fails_while_reading(cell: &RefCell<i32>) -> bool {
    let reading = cell.borrow(); // préstamo compartido vivo
    let attempt = cell.try_borrow_mut(); // viola "muchas & o una &mut"
    let failed = attempt.is_err();
    drop(reading);
    failed
}

pub type SharedLog = Rc<RefCell<Vec<String>>>;

pub fn new_shared_log() -> SharedLog {
    Rc::new(RefCell::new(Vec::new()))
}

pub struct Logger {
    prefix: String,
    log: SharedLog,
}

impl Logger {
    pub fn new(log: &SharedLog, prefix: &str) -> Logger {
        Logger { prefix: prefix.to_string(), log: Rc::clone(log) }
    }

    pub fn log(&self, msg: &str) {
        self.log.borrow_mut().push(format!("[{}] {}", self.prefix, msg));
    }
}

#[derive(Debug)]
pub struct BankAccount {
    pub balance: i64,
}

pub type SharedAccount = Rc<RefCell<BankAccount>>;

pub fn new_account(balance: i64) -> SharedAccount {
    Rc::new(RefCell::new(BankAccount { balance }))
}

pub struct Customer {
    pub name: String,
    pub accounts: Vec<SharedAccount>,
}

impl Customer {
    pub fn new(name: &str) -> Customer {
        Customer { name: name.to_string(), accounts: Vec::new() }
    }

    pub fn join(&mut self, account: &SharedAccount) {
        self.accounts.push(Rc::clone(account));
    }

    pub fn deposit(&self, index: usize, amount: i64) -> bool {
        match self.accounts.get(index) {
            Some(account) => {
                account.borrow_mut().balance += amount;
                true
            }
            None => false,
        }
    }

    pub fn total_balance(&self) -> i64 {
        self.accounts.iter().map(|a| a.borrow().balance).sum()
    }
}

struct Node<T> {
    value: T,
    next: Option<Box<Node<T>>>,
}

pub struct LinkedStack<T> {
    head: Option<Box<Node<T>>>,
    len: usize,
}

impl<T> LinkedStack<T> {
    pub fn new() -> LinkedStack<T> {
        LinkedStack { head: None, len: 0 }
    }

    pub fn push(&mut self, value: T) {
        let old_head = self.head.take();
        self.head = Some(Box::new(Node { value, next: old_head }));
        self.len += 1;
    }

    pub fn pop(&mut self) -> Option<T> {
        self.head.take().map(|node| {
            self.head = node.next; // movemos la cola fuera del Box que vamos a liberar
            self.len -= 1;
            node.value
        })
    }

    pub fn peek(&self) -> Option<&T> {
        self.head.as_ref().map(|node| &node.value)
    }

    pub fn len(&self) -> usize {
        self.len
    }

    pub fn is_empty(&self) -> bool {
        self.head.is_none()
    }

    pub fn into_vec(mut self) -> Vec<T> {
        let mut out = Vec::with_capacity(self.len);
        while let Some(v) = self.pop() {
            out.push(v);
        }
        out
    }
}

impl<T> Default for LinkedStack<T> {
    fn default() -> Self {
        LinkedStack::new()
    }
}

pub struct Noisy {
    pub name: String,
    pub log: SharedLog,
}

impl Drop for Noisy {
    fn drop(&mut self) {
        self.log.borrow_mut().push(format!("drop {}", self.name));
    }
}

// Las variables locales se liberan en orden INVERSO al de su declaración.
pub fn drop_order_demo(log: &SharedLog) {
    let _a = Noisy { name: "a".to_string(), log: Rc::clone(log) };
    let _b = Noisy { name: "b".to_string(), log: Rc::clone(log) };
}
