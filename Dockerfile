FROM gcc:latest

# Set working directory
WORKDIR /app

# Copy project files
COPY . .

# Install dependencies
RUN apt-get update && apt-get install -y make

# Build the project
RUN make

# Run the program
CMD ["a.out"]