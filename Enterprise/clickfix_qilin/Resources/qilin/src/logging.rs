use aes::Aes256;
use aes::cipher::{Array, KeyIvInit, StreamCipher};
use base64::{Engine as _, engine::general_purpose};
use chrono::{DateTime, Utc};
use hybrid_array::sizes::U32;
use rand::random;
use std::env;
use std::fs::{File, OpenOptions};
use std::io::Write;
use std::process::exit;
use std::thread;
use encryptliterals::{esl};

use std::cell::RefCell;

// Each thread maintains its own log file
thread_local! {
    static THREAD_LOG_FILE: RefCell<Option<File>> = { 
        RefCell::new(None) 
    };
}

// key: 91f258221da23ff84762412be0e912724089aa8d46d44580962200076eb072e3
const LOG_AES_KEY: [u8; 32] = [0x91,0xf2,0x58,0x22,0x1d,0xa2,0x3f,0xf8,0x47,0x62,0x41,0x2b,0xe0,0xe9,0x12,0x72,0x40,0x89,0xaa,0x8d,0x46,0xd4,0x45,0x80,0x96,0x22,0x00,0x07,0x6e,0xb0,0x72,0xe3];

pub fn log_info(message: String) {
    let logtype: String = format!("{}", esl!("[INFO]"));
    writelog(logtype, message);
}

pub fn log_warn(message: String) {
    let logtype: String = format!("{}", esl!("[WARN]"));
    writelog(logtype, message);
}

pub fn log_error(message: String) {
    let logtype: String = format!("{}", esl!("[ERROR]"));
    writelog(logtype, message);
}

pub fn log_debug(message: String) {
    let logtype: String = format!("{}", esl!("[DEBUG]"));
    writelog(logtype, message);
}

pub fn writelog(logtype: String, message: String) {
    let thread_id: String = format!("{:?}", thread::current().id());
    let logtime: DateTime<Utc> = Utc::now();
    let logline: String = format!("{} [{}] {}", logtype, logtime, message);

    let encrypted_payload = encrypt_log_message(logline.clone());
    let encoded_line = general_purpose::STANDARD.encode(encrypted_payload);

    THREAD_LOG_FILE.with_borrow_mut(|f| { 
        if f.is_none() {
            // Create new handle
            let temppath = env::var(&format!("{}",  esl!("temp"))).expect(&format!("{}", esl!("TEMP environment variable not found")));
            let log_file_dir = format!("{}{}", temppath, esl!("\\BLOG")); // should be %temp%\BLOG
            let log_path = format!("{}\\B{}.log", log_file_dir, thread_id);
            match std::fs::create_dir_all(&log_file_dir) {
                Ok(_) => {},
                Err(e) => {
                    eprintln!("{} {}: {}", esl!("Failed to create log directory"), log_file_dir, e);
                    exit(8);
                }
            };
            match OpenOptions::new().write(true).append(true).create(true).open(&log_path) {
                Ok(file_handle) => {
                    let _ = f.insert(file_handle);
                },
                Err(e) => {
                    eprintln!("{} {}: {}", esl!("Failed to open log file"), log_path, e);
                }
            };
        }
    });
    THREAD_LOG_FILE.with_borrow_mut(|f| { 
        match f {
            Some(handle) => {
                #[cfg(debug_assertions)]
                let _ = writeln!(handle, "{}", logline);
                
                #[cfg(not(debug_assertions))]
                let _ = writeln!(handle, "{}", encoded_line);
                let _ = handle.flush();
            },
            None => {}
        }
    });
}

fn encrypt_log_message(message: String) -> Vec<u8> {
    type Aes256Ctr128BE = ctr::Ctr128BE<Aes256>;
    let iv = random::<[u8;16]>();

    let mut buf = message.into_bytes().to_vec();

    let key_array: aes::cipher::Array<_, U32> = Array::from(LOG_AES_KEY);
    let mut cipher = Aes256Ctr128BE::new(&key_array, &iv.into());
    cipher.apply_keystream(&mut buf);

    // Concatenate IV and ciphertext
    let mut ciphertext = Vec::new();

    for i in iv {
        ciphertext.push(i);
    }

    for b in buf {
        ciphertext.push(b);
    }
    ciphertext
}