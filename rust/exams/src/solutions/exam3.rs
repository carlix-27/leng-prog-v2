//! Solución de referencia del examen 3.

use std::cell::RefCell;
use std::rc::Rc;

// No hace falta Box: Vec<Node> ya guarda los hijos en el heap, así que Node
// tiene tamaño fijo (el del String más el del Vec).
#[derive(Debug, Clone, PartialEq)]
pub enum Node {
    File { name: String, size: u64 },
    Dir { name: String, children: Vec<Node> },
}

pub fn file(name: &str, size: u64) -> Node {
    Node::File { name: name.to_string(), size }
}

pub fn dir(name: &str, children: Vec<Node>) -> Node {
    Node::Dir { name: name.to_string(), children }
}

impl Node {
    pub fn name(&self) -> &str {
        match self {
            Node::File { name, .. } | Node::Dir { name, .. } => name,
        }
    }

    pub fn total_size(&self) -> u64 {
        match self {
            Node::File { size, .. } => *size,
            Node::Dir { children, .. } => children.iter().map(Node::total_size).sum(),
        }
    }

    pub fn count_files(&self) -> usize {
        match self {
            Node::File { .. } => 1,
            Node::Dir { children, .. } => children.iter().map(Node::count_files).sum(),
        }
    }

    pub fn find(&self, path: &str) -> Option<&Node> {
        let mut current = self;
        for part in path.split('/').filter(|p| !p.is_empty()) {
            match current {
                Node::Dir { children, .. } => {
                    current = children.iter().find(|c| c.name() == part)?;
                }
                Node::File { .. } => return None,
            }
        }
        Some(current)
    }

    pub fn paths(&self) -> Vec<String> {
        let mut out = Vec::new();
        collect(self, "", &mut |path, _| {
            out.push(path.to_string());
        });
        out
    }
}

/// Recorre los archivos debajo de `node` y llama a `visit` con su ruta relativa.
fn collect(node: &Node, prefix: &str, visit: &mut dyn FnMut(&str, &Node)) {
    match node {
        Node::File { name, .. } => {
            // Si `node` es la raíz y es un archivo, la ruta es su nombre.
            let path = if prefix.is_empty() { name.clone() } else { prefix.to_string() };
            visit(&path, node);
        }
        Node::Dir { children, .. } => {
            for child in children {
                let path = if prefix.is_empty() {
                    child.name().to_string()
                } else {
                    format!("{prefix}/{}", child.name())
                };
                match child {
                    Node::File { .. } => visit(&path, child),
                    Node::Dir { .. } => collect(child, &path, visit),
                }
            }
        }
    }
}

pub trait Filter {
    fn accepts(&self, name: &str, size: u64) -> bool;
}

pub struct MinSize(pub u64);
pub struct Extension(pub String);
pub struct And(pub Box<dyn Filter>, pub Box<dyn Filter>);
pub struct Not(pub Box<dyn Filter>);

impl Filter for MinSize {
    fn accepts(&self, _name: &str, size: u64) -> bool {
        size >= self.0
    }
}

impl Filter for Extension {
    fn accepts(&self, name: &str, _size: u64) -> bool {
        name.ends_with(&format!(".{}", self.0))
    }
}

impl Filter for And {
    fn accepts(&self, name: &str, size: u64) -> bool {
        self.0.accepts(name, size) && self.1.accepts(name, size)
    }
}

impl Filter for Not {
    fn accepts(&self, name: &str, size: u64) -> bool {
        !self.0.accepts(name, size)
    }
}

pub fn search(root: &Node, filter: &dyn Filter) -> Vec<String> {
    let mut out = Vec::new();
    collect(root, "", &mut |path, node| {
        if let Node::File { name, size } = node {
            if filter.accepts(name, *size) {
                out.push(path.to_string());
            }
        }
    });
    out
}

#[derive(Debug)]
pub struct Quota {
    pub used: u64,
    pub limit: u64,
}

#[derive(Debug, PartialEq)]
pub enum QuotaError {
    Exceeded { requested: u64, available: u64 },
}

pub fn team_quota(limit: u64) -> Rc<RefCell<Quota>> {
    Rc::new(RefCell::new(Quota { used: 0, limit }))
}

pub struct User {
    pub name: String,
    quota: Rc<RefCell<Quota>>,
}

impl User {
    pub fn new(name: &str, quota: &Rc<RefCell<Quota>>) -> User {
        User { name: name.to_string(), quota: Rc::clone(quota) }
    }

    pub fn available(&self) -> u64 {
        let q = self.quota.borrow();
        q.limit - q.used
    }

    pub fn upload(&self, size: u64) -> Result<u64, QuotaError> {
        let available = self.available(); // el borrow() termina acá
        if size > available {
            return Err(QuotaError::Exceeded { requested: size, available });
        }
        self.quota.borrow_mut().used += size;
        Ok(available - size)
    }

    pub fn delete(&self, size: u64) {
        let mut q = self.quota.borrow_mut();
        q.used = q.used.saturating_sub(size);
    }
}
