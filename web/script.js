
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
  var sourceCode = document.getElementById("code").value;
  var outputDiv = document.getElementById("output");

  outputDiv.style.color = "black";
  outputDiv.innerText = "Running, please wait...";

  fetch("/compile", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({
      lang: language,
      code: sourceCode
    })
  })
  .then(function (response) {
    return response.json();
  })
  .then(function (result) {
    if (result.errors) {
      outputDiv.style.color = "red";
      outputDiv.innerText = result.errors;
    } else {
      outputDiv.style.color = "black";
      outputDiv.innerText = result.output || "No output";
    }
  })
  .catch(function (error) {
    outputDiv.style.color = "red";
    outputDiv.innerText = "Could not connect to Flask server.";
  });
}
