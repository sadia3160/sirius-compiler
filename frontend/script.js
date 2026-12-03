
var cCode = `#include <stdio.h>

int main() {
    printf("Hello, World!");
    return 0;
}`;

var cppCode = `#include <iostream>
using namespace std;

int main() {
    cout << "Hello, World!";
    return 0;
}`;

var javaCode = `public class Main {
    public static void main(String[] args) {
        System.out.println("Hello, World!");
    }
}`;


var language = "c";


document.getElementById("code").value = cCode;



function chooseLanguage(name) {
  language = name;

  
  document.getElementById("btnC").className = "";
  document.getElementById("btnCpp").className = "";
  document.getElementById("btnJava").className = "";

  
  if (name == "c") {
    document.getElementById("btnC").className = "selected";
    document.getElementById("code").value = cCode;
  }
  if (name == "cpp") {
    document.getElementById("btnCpp").className = "selected";
    document.getElementById("code").value = cppCode;
  }
  if (name == "java") {
    document.getElementById("btnJava").className = "selected";
    document.getElementById("code").value = javaCode;
  }
}



function runCode() {

  
  var languageId = 50;                  
  if (language == "cpp") { languageId = 54; }
  if (language == "java") { languageId = 62; }

  var sourceCode = document.getElementById("code").value;
  var inputText = document.getElementById("inputBox").value;

  document.getElementById("output").innerText = "Running, please wait...";

  
  fetch("https://ce.judge0.com/submissions?base64_encoded=false&wait=true", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({
      language_id: languageId,
      source_code: sourceCode,
      stdin: inputText
    })
  })
  .then(function (response) {
    return response.json();
  })
  .then(function (result) {
    

    if (result.compile_output) {
      
      document.getElementById("output").innerText = result.compile_output;
    } else if (result.stderr) {
      
      document.getElementById("output").innerText = result.stderr;
    } else if (result.stdout) {
      
      document.getElementById("output").innerText = result.stdout;
    } else {
      document.getElementById("output").innerText = "No output";
    }
  })
  .catch(function (error) {
    
    document.getElementById("output").innerText = "Something went wrong. Please check your internet connection.";
  });
}