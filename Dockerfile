# Stage 1: Compile and test the C program
FROM gcc:14-bookworm AS builder

# Create the working directory inside the image
WORKDIR /app

# Copy the source code and testing script
COPY merchant.c test.sh ./

# Compile the program and run all automated tests
RUN bash test.sh

# Stage 2: Create a lightweight runtime image
FROM debian:bookworm-slim

# Set the application directory
WORKDIR /app

# Copy only the compiled program from the builder
COPY --from=builder /app/merchant ./merchant

# Run the program without administrator privileges
USER 10001:10001

# Define the executable
ENTRYPOINT ["./merchant"]

# Default calculator arguments
CMD ["7", "3", "50", "20", "40", "5"]