# Image Processing Client-Server

A distributed image processing application written in **C** using a client-server architecture. The project allows clients to submit image processing tasks that are handled by worker processes connected to a central server.

## Features

- Client-server communication using sockets
- Distributed image processing
- Worker-based task execution
- Support for common image formats (BMP, JPEG, PNG)
- Concurrent request handling
- Modular architecture

## Project Structure

```text
image-processing-client-server/
├── includes/
├── src/
├── images_in/
├── docs/
│   ├── project_report.pdf
│   ├── installation_manual.pdf
│   ├── technical_manual.pdf
│   └── license.pdf
├── Makefile
├── README.md
├── LICENSE
└── .gitignore
```

## Technologies

- C
- POSIX Sockets
- GCC
- Make

## Build

Compile the project with:

```bash
make
```

## Usage

Start the server:

```bash
./server
```

Start one or more workers:

```bash
./worker
```

Run the client:

```bash
./client
```

Follow the prompts to submit image processing tasks.

## Documentation

Additional documentation is available in the `docs/` directory:

- Project report
- Installation manual
- Technical manual
- Project license

## Learning Objectives

This project was developed as part of an Operating Systems course and demonstrates:

- Client-server programming
- Network communication
- Process management
- Concurrent programming
- Image processing
- Modular software design

## Author

**Kenza Yousfi**

Bachelor's Degree in Computer Science  
University of Rouen Normandy
