use std::error::Error;
use std::process::{Command, Output};
use encryptliterals::{esl};

use crate::logging::log_info;

pub fn exec_program(program: &str, args: &str) -> Result<Output, Box<dyn Error>>{
    let logmessage: String = format!("{}{}{}{}", esl!("Executing "), program, esl!(" with args "), args);
    log_info(logmessage);
    let output = match Command::new(program)
        .args(args.split_whitespace())
        .output() {
            Ok(o) => o,
            Err(e) => {
                Err(format!("{}{}{}{}: {}", esl!("Failed to execute "), program, esl!(" with args "), args, e))?
        }
    };
    let logexit: String = format!("{}{}{}", program, esl!(" exited with status of "), output.status);
    log_info(logexit);
    Ok(output)
}