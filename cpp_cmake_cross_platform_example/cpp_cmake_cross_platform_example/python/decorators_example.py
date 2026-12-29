import functools
import time
import logging

logging.basicConfig(level=logging.INFO,
                    format="%(asctime)s [%(levelname)s] %(message)s")

def log_call(func):
    """Decorator: log function entry and exit."""
    @functools.wraps(func)
    def wrapper(*args, **kwargs):
        logging.info("Calling %s", func.__name__)
        result = func(*args, **kwargs)
        logging.info("%s finished", func.__name__)
        return result
    return wrapper

def measure_time(func):
    """Decorator: measure execution duration."""
    @functools.wraps(func)
    def wrapper(*args, **kwargs):
        start = time.perf_counter()
        try:
            return func(*args, **kwargs)
        finally:
            logging.info("%s took %.3f ms",
                         func.__name__, (time.perf_counter() - start) * 1000)
    return wrapper

@log_call
@measure_time
def calculate():
    time.sleep(0.2)
    return 42

if __name__ == "__main__":
    print("Result:", calculate())
